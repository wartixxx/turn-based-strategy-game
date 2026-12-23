#include "baseHero.hpp"
#include "effectType.hpp"
#include "gameError.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <utility>

namespace tbs
{

BaseHero::BaseHero(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side)
    : BaseUnit(maxHealth, attackDamage, attackRange, posX, posY, std::move(field), side)
{
    std::cout << "BaseHero создан\n";
}

BaseHero::~BaseHero() noexcept
{
    std::cout << "BaseHero уничтожен\n";
}

bool BaseHero::MoveTo(int x, int y)
{
    if (!IsAlive())
        return false;
    if (HasEffect(EffectType::eStun))
    {
        std::cout << "  оглушение: действие пропущено\n";
        return false;
    }
    if (HasEffect(EffectType::eRoots))
    {
        std::cout << "  оковы: перемещение запрещено\n";
        return false;
    }
    if (m_movePoints <= 0)
    {
        std::cout << "  нет очков перемещения\n";
        return false;
    }

    const int dx = std::abs(x - GetPosX());
    const int dy = std::abs(y - GetPosY());
    const bool adjacent = dx <= 1 && dy <= 1;
    const bool doubleStraight = (dx == 2 && dy == 0) || (dx == 0 && dy == 2);
    if ((dx == 0 && dy == 0) || (!adjacent && !doubleStraight))
    {
        std::cout << "  перемещение возможно на соседнюю клетку или на две клетки прямо\n";
        return false;
    }

    const int cost = ((dx == 1 && dy == 1) || doubleStraight) ? 2 : 1;
    if (m_movePoints < cost)
    {
        std::cout << "  нет очков перемещения для этого шага\n";
        return false;
    }

    if (doubleStraight)
    {
        const int stepX = (x > GetPosX()) - (x < GetPosX());
        const int stepY = (y > GetPosY()) - (y < GetPosY());
        const int middleX = GetPosX() + stepX;
        const int middleY = GetPosY() + stepY;
        if (!IsCellFree(middleX, middleY))
        {
            std::cout << "  путь заблокирован\n";
            return false;
        }
    }

    if (!MoveInField(x, y))
    {
        std::cout << "  клетка (" << x << ", " << y << ") недоступна\n";
        return false;
    }

    m_movePoints -= cost;
    return true;
}

void BaseHero::Heal(int amount)
{
    if (!IsAlive())
        return;
    RestoreHealth(amount);
}

void BaseHero::TakeDamage(int damage)
{
    if (!IsAlive())
        return;

    BaseUnit::TakeDamage(damage);
    if (IsAlive())
        return;

    std::cout << "  герой #" << GetId() << " погиб\n";
    ClearEffects();
}

void BaseHero::Attack(BaseUnit& target)
{
    if (HasEffect(EffectType::eStun))
        throw HeroCannotAct{ "оглушен" };
    if (HasEffect(EffectType::eWeakness))
        throw HeroCannotAct{ "бессилен" };
    if (m_actionPoints <= 0)
        throw HeroCannotAct{ "нет очков действия" };

    BaseUnit::Attack(target);
    --m_actionPoints;
}

void BaseHero::TakeSpellDamage(int damage)
{
    TakeDamage(damage);
}

void BaseHero::HealFromSpell(int amount)
{
    if (!IsAlive())
        return;
    RestoreHealth(amount);
}

void BaseHero::AddEffect(EffectType type, int turns, int power)
{
    if (!IsAlive())
        return;

    m_effects.push_back({type, turns, power});
    std::cout << " эффект: " << ToString(type) << " (" << turns << " x.)\n";
}

void BaseHero::ClearEffects()
{
    if (m_effects.empty())
        return;
    m_effects.clear();
    std::cout << "  все эффекты сняты\n";
}

bool BaseHero::HasEffect(EffectType type) const
{
    return std::any_of(m_effects.begin(), m_effects.end(),
        [type](const ActiveEffect& effect) { return effect.m_type == type;});
}

void BaseHero::BeginTurn()
{
    m_movePoints = 2;
    m_actionPoints = 1;

    if (!IsAlive() || m_effects.empty())
        return;

    std::cout << "  начало хода героя #" << GetId() << ":\n";

    std::ranges::for_each(m_effects, [this](const ActiveEffect& effect)
    {
        if (effect.m_type != EffectType::ePoison)
            return;

        const int damage = std::min(effect.m_power, GetHealth() - 1);
        if (damage > 0)
        {
            TakeDamage(damage);
            std::cout << " отравление: -" << damage << " HP\n";
        }
        else
        {
            std::cout << " отравление: HP не опускается ниже 1\n";
        }
    });
}

void BaseHero::EndTurn()
{
    m_movePoints = 0;
    m_actionPoints = 0;

    if (m_effects.empty())
        return;

    std::ranges::for_each(m_effects, [](ActiveEffect& effect)
    {
        --effect.m_turnsLeft;
        if (effect.m_turnsLeft <= 0)
            std::cout << "  эффект " << ToString(effect.m_type) << " закончился\n";
    });

    std::erase_if(m_effects, [](const ActiveEffect& effect)
    {
        return effect.m_turnsLeft <= 0;
    });
}

int BaseHero::GetMovePoints() const
{
    return m_movePoints;
}

int BaseHero::GetActionPoints() const
{
    return m_actionPoints;
}

std::span<const ActiveEffect> BaseHero::GetEffects() const
{
    return m_effects;
}

void BaseHero::SpendActionPoint()
{
    if (m_actionPoints <= 0)
        throw HeroCannotAct{ "нет очков действия" };
    --m_actionPoints;
}

}  // namespace tbs