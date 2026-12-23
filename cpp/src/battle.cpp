#include "battle.hpp"

#include "baseHero.hpp"
#include "baseUnit.hpp"
#include "effectType.hpp"
#include "field.hpp"
#include "gameError.hpp"
#include "iAbility.hpp"
#include "iEffectTarget.hpp"
#include "level.hpp"
#include "mage.hpp"
#include "position.hpp"
#include "squad.hpp"
#include "tower.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <memory>
#include <optional>
#include <ranges>

namespace tbs
{

namespace
{

BaseUnit* FindNearestAlive(const Squad& squad, const BaseUnit& from)
{
    auto candidates = squad.GetUnits()
        | std::views::filter([](const std::unique_ptr<BaseUnit>& unit)
          {
              return unit->IsAlive();
          })
        | std::views::transform([](const std::unique_ptr<BaseUnit>& unit)
          {
              return unit.get();
          });

    const auto distanceSquared = [&from](const BaseUnit* unit)
    {
        const int dx = unit->GetPosX() - from.GetPosX();
        const int dy = unit->GetPosY() - from.GetPosY();
        return dx * dx + dy * dy;
    };

    const auto closer = [&distanceSquared](const BaseUnit* left, const BaseUnit* right)
    {
        const int leftDistance = distanceSquared(left);
        const int rightDistance = distanceSquared(right);
        if (leftDistance != rightDistance)
            return leftDistance < rightDistance;
        if (left->GetHealth() != right->GetHealth())
            return left->GetHealth() < right->GetHealth();
        return left->GetId() < right->GetId();
    };

    const auto end = candidates.end();
    const auto best = std::ranges::min_element(candidates, closer);
    return best == end ? nullptr : *best;
}

}  // namespace

Battle::Battle(int seed)
    : m_seed{ seed }
{
}

Battle::~Battle() = default;

void Battle::Initialize(int fieldSize)
{
    m_field = std::make_shared<Field>(fieldSize);
    m_players = std::make_unique<Squad>(Side::ePlayer, m_field);
    m_enemies = std::make_unique<Squad>(Side::eEnemy, m_field);
    BaseUnit::ResetIdCounter();
    m_queue = TurnQueue{};
    m_current = nullptr;
    m_winner.reset();
    m_finished = false;
}

void Battle::Start(const Level& level)
{
    m_level = &level;
    m_finished = false;
    m_current = nullptr;
    m_winner.reset();
    level.Setup(*this);
}

const Squad& Battle::AlliesOf(Side side) const
{
    return side == Side::ePlayer ? *m_players : *m_enemies;
}

const Squad& Battle::OpponentsOf(Side side) const
{
    return side == Side::ePlayer ? *m_enemies : *m_players;
}

void Battle::TakeTowerTurn(Tower& tower)
{
    const Squad& targets = OpponentsOf(tower.GetSide());
    if (BaseUnit* target = tower.ChooseTarget(targets))
    {
        std::cout << tower.Describe() << " выбирает цель " << target->Describe() << '\n';
        tower.Attack(*target);
    }
    else
    {
        std::cout << tower.Describe() << " пропускает ход: целей в радиусе нет\n";
    }
}

void Battle::MoveAiToward(BaseHero& hero, const BaseUnit& target)
{
    const std::array<Position, 8> directions{
        Position{ 1, 0 },
        Position{ -1, 0 },
        Position{ 0, 1 },
        Position{ 0, -1 },
        Position{ 1, 1 },
        Position{ 1, -1 },
        Position{ -1, 1 },
        Position{ -1, -1 },
    };

    while (hero.GetMovePoints() > 0 && !hero.CanReach(target))
    {
        const Position current = hero.GetPosition();
        auto candidates = directions
            | std::views::transform([&current](const Position& step)
              {
                  return current + step;
              })
            | std::views::filter([this, &hero, &current](const Position& pos)
              {
                  if (!GetField().IsFree(pos))
                      return false;
                  const bool diagonal = pos.GetX() != current.GetX()
                      && pos.GetY() != current.GetY();
                  return !diagonal || hero.GetMovePoints() >= 2;
              });

        const auto distanceToTarget = [&target](const Position& pos)
        {
            const int dx = target.GetPosX() - pos.GetX();
            const int dy = target.GetPosY() - pos.GetY();
            return dx * dx + dy * dy;
        };

        const auto end = candidates.end();
        const auto best = std::ranges::min_element(candidates,
            [&distanceToTarget](const Position& left, const Position& right)
            {
                return distanceToTarget(left) < distanceToTarget(right);
            });

        if (best == end || distanceToTarget(*best) >= distanceToTarget(current))
            break;

        const Position next = *best;
        if (!hero.MoveTo(next.GetX(), next.GetY()))
            break;
    }
}

bool Battle::TryAiAbility(Mage& mage)
{
    if (mage.GetActionPoints() <= 0)
        return false;
    if (mage.HasEffect(EffectType::eWeakness) || mage.HasEffect(EffectType::eStun))
        return false;

    const IAbility* ability = mage.GetAbility();
    if (!ability || mage.GetMana() < ability->GetManaCost())
        return false;

    const Squad& candidatesSquad = ability->TargetsAllies()
        ? AlliesOf(mage.GetSide())
        : OpponentsOf(mage.GetSide());

    const auto inAbilityRange = [this, &mage, ability](const BaseUnit* unit)
    {
        if (!unit->IsAlive())
            return false;
        if (dynamic_cast<const IEffectTarget*>(unit) == nullptr)
            return false;

        const double distance = GetField().Distance(
            mage.GetPosX(), mage.GetPosY(), unit->GetPosX(), unit->GetPosY());
        if (distance > ability->GetRange())
            return false;

        if (ability->TargetsAllies() && unit->GetHealth() >= unit->GetMaxHealth())
            return false;

        return true;
    };

    auto candidates = candidatesSquad.GetUnits()
        | std::views::transform([](const std::unique_ptr<BaseUnit>& unit)
          {
              return unit.get();
          })
        | std::views::filter(inAbilityRange);

    const auto end = candidates.end();
    const auto best = std::ranges::min_element(candidates,
        [](const BaseUnit* left, const BaseUnit* right)
        {
            if (left->GetHealth() != right->GetHealth())
                return left->GetHealth() < right->GetHealth();
            return left->GetId() < right->GetId();
        });

    if (best == end)
        return false;

    try
    {
        mage.CastActiveAbility(**best);
        return true;
    }
    catch (const GameError& error)
    {
        std::cout << "  способность не применена: " << error.what() << '\n';
        return false;
    }
}

void Battle::TakeAiTurn(BaseHero& hero)
{
    BaseUnit* target = FindNearestAlive(OpponentsOf(hero.GetSide()), hero);

    std::cout << hero.Describe() << " (компьютер): действует\n";

    if (target != nullptr)
        MoveAiToward(hero, *target);

    if (hero.HasEffect(EffectType::eWeakness))
    {
        std::cout << "  бессилие: атака и способности недоступны\n";
        return;
    }

    if (auto* mage = dynamic_cast<Mage*>(&hero))
    {
        if (TryAiAbility(*mage))
            return;
    }

    if (target == nullptr)
    {
        std::cout << "  целей для атаки нет\n";
        return;
    }

    if (hero.GetActionPoints() > 0 && target->IsAlive() && hero.CanReach(*target))
    {
        hero.Attack(*target);
        return;
    }

    std::cout << "  " << hero.Describe() << " пропускает атаку: цель вне дальности\n";
}

void Battle::NextTurn()
{
    if (m_finished)
        return;
    if (!m_level || !m_players || !m_enemies)
        throw GameError{ "бой не начат" };

    if (m_current != nullptr)
    {
        if (auto* hero = dynamic_cast<BaseHero*>(m_current))
        {
            if (hero->IsAlive())
            {
                hero->EndTurn();
                std::cout << hero->Describe() << " завершает ход\n";
            }
        }
        m_current = nullptr;
        m_queue.SkipDead();
        if (CheckVictory())
            return;
    }

    BaseUnit* unit = m_queue.Next();
    if (!unit)
    {
        (void)CheckVictory();
        m_finished = true;
        return;
    }

    if (auto* tower = dynamic_cast<Tower*>(unit))
    {
        TakeTowerTurn(*tower);
        m_queue.SkipDead();
        (void)CheckVictory();
        return;
    }

    if (auto* hero = dynamic_cast<BaseHero*>(unit))
    {
        hero->BeginTurn();
        if (!hero->IsAlive())
        {
            m_queue.SkipDead();
            (void)CheckVictory();
            return;
        }

        if (auto* mage = dynamic_cast<Mage*>(hero))
            mage->RestoreMana();

        if (hero->HasEffect(EffectType::eStun))
        {
            std::cout << hero->Describe() << " оглушён и пропускает ход\n";
            hero->EndTurn();
            m_queue.SkipDead();
            (void)CheckVictory();
            return;
        }

        if (hero->GetSide() == Side::eEnemy)
        {
            TakeAiTurn(*hero);
            hero->EndTurn();
            m_queue.SkipDead();
            (void)CheckVictory();
            return;
        }

        m_current = hero;
        std::cout << "Ход: " << hero->Describe() << '\n';
    }
}

std::optional<Side> Battle::CheckVictory()
{
    if (m_finished)
        return m_winner;
    if (!m_level || !m_players || !m_enemies)
        return std::nullopt;

    if (m_level->IsVictoryMet(*m_enemies))
    {
        m_finished = true;
        m_winner = Side::ePlayer;
        std::cout << "Победа игрока: все вражеские юниты уничтожены\n";
        return m_winner;
    }

    if (m_level->IsVictoryMet(*m_players))
    {
        m_finished = true;
        m_winner = Side::eEnemy;
        std::cout << "Поражение игрока: все его юниты уничтожены\n";
        return m_winner;
    }

    return std::nullopt;
}

bool Battle::IsFinished() const
{
    return m_finished;
}

Squad& Battle::GetPlayers()
{
    return *m_players;
}

const Squad& Battle::GetPlayers() const
{
    return *m_players;
}

Squad& Battle::GetEnemies()
{
    return *m_enemies;
}

const Squad& Battle::GetEnemies() const
{
    return *m_enemies;
}

Field& Battle::GetField()
{
    return *m_field;
}

const Field& Battle::GetField() const
{
    return *m_field;
}

TurnQueue& Battle::GetQueue()
{
    return m_queue;
}

const TurnQueue& Battle::GetQueue() const
{
    return m_queue;
}

BaseUnit* Battle::GetCurrentUnit()
{
    return m_current;
}

const BaseUnit* Battle::GetCurrentUnit() const
{
    return m_current;
}

int Battle::GetSeed() const
{
    return m_seed;
}

const Level* Battle::GetLevel() const
{
    return m_level;
}

std::optional<Side> Battle::GetWinner() const
{
    return m_winner;
}

}  // namespace tbs