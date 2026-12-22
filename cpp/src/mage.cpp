#include "mage.hpp"
#include "electricChargeAbility.hpp"
#include "explosionAbility.hpp"
#include "freezeAbility.hpp"
#include "healAbility.hpp"
#include "snakeBiteAbility.hpp"
#include "gameError.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <cmath>

namespace tbs
{

Mage::Mage(int x, int y, std::weak_ptr<Field> field, Side side)
    : BaseHero(100, 10, 3.0, x, y, std::move(field), side)
    , m_mana{ 150 }
    , m_maxMana{ 150 }
    , m_ability{ std::make_unique<HealAbility>() }
{
    std::cout << "Mage создан\n";
}

Mage::Mage(const Mage& other)
    : BaseHero(other)
    , m_mana{ other.m_mana }
    , m_maxMana{ other.m_maxMana }
    , m_ability{ other.m_ability ? other.m_ability->Clone() : nullptr }
    , m_lastAbilityName{ other.m_lastAbilityName }
{
    std::cout << "Mage(копия, глубокое копирование способности)\n";
}

Mage::Mage(Mage&& other) noexcept
    : BaseHero(std::move(other))
    , m_mana{ other.m_mana }
    , m_maxMana{ other.m_maxMana }
    , m_ability{ std::move(other.m_ability) }
    , m_lastAbilityName{ std::move(other.m_lastAbilityName) }
{
    other.m_mana = 0;
    std::cout << "Mage(перемещение)\n";
}

Mage& Mage::operator=(const Mage& other)
{
    if (this == &other)
        return *this;

    BaseHero::operator=(other);
    m_mana = other.m_mana;
    m_maxMana = other.m_maxMana;
    m_ability = other.m_ability ? other.m_ability->Clone() : nullptr;
    m_lastAbilityName = other.m_lastAbilityName;

    std::cout << "Mage::operator=(копия)\n";
    return *this;
}

Mage& Mage::operator=(Mage&& other) noexcept
{
    if (this == &other)
        return *this;

    BaseHero::operator=(std::move(other));
    m_mana = other.m_mana;
    m_maxMana = other.m_maxMana;
    m_ability = std::move(other.m_ability);
    m_lastAbilityName = std::move(other.m_lastAbilityName);
    other.m_mana = 0;

    std::cout << "Mage::operator=(перемещение)\n";
    return *this;
}

Mage::~Mage() noexcept
{
    std::cout << "Mage уничтожен\n";
}

int Mage::GetMana() const
{
    return m_mana;
}

int Mage::GetMaxMana() const
{
    return m_maxMana;
}

const IAbility* Mage::GetAbility() const
{
    return m_ability.get();
}

std::string Mage::GetAbilityName() const
{
    return m_ability ? m_ability->GetName() : std::string{ "нет" };
}

void Mage::BeginTurn()
{
    BaseHero::BeginTurn();
    m_lastAbilityName.clear();
}

void Mage::SelectAbility(std::unique_ptr<IAbility> ability)
{
    if (!ability)
        return;

    std::cout << "Mage #" << GetId() << " выбирает способность: " << ability->GetName() << '\n';
    m_ability = std::move(ability);
}

std::vector<std::unique_ptr<IAbility>> Mage::GetAvailableAbilities()
{
    std::vector<std::unique_ptr<IAbility>> abilities;
    abilities.push_back(std::make_unique<HealAbility>());
    abilities.push_back(std::make_unique<FreezeAbility>());
    abilities.push_back(std::make_unique<SnakeBiteAbility>());
    abilities.push_back(std::make_unique<ExplosionAbility>());
    abilities.push_back(std::make_unique<ElectricChargeAbility>());
    return abilities;
}

void Mage::CastActiveAbility(BaseUnit& target)
{
    if (!IsAlive())
        throw HeroCannotAct{ "маг мертв" };
    if (!m_ability)
        throw GameError{ "способность не выбрана" };

    if (HasEffect(EffectType::eStun))
        throw HeroCannotAct{ "оглушен" };
    if (HasEffect(EffectType::eWeakness))
        throw HeroCannotAct{ "бессилен" };
    if (GetActionPoints() <= 0)
        throw HeroCannotAct{ "нет очков действия" };

    if (!target.IsAlive())
        throw InvalidTarget{ "цель уже мертва" };

    auto* effectTarget = dynamic_cast<IEffectTarget*>(&target);
    if (!effectTarget)
        throw InvalidTarget{ "юнит #" + std::to_string(target.GetId()) + " не герой" };

    const bool targetIsAlly = !IsEnemy(target);
    if (m_ability->TargetsAllies() != targetIsAlly)
        throw InvalidTarget{ "«" + m_ability->GetName() + (m_ability->TargetsAllies() ? "» применяется только к союзникам" : "» применяется только к врагам") };

    const double dx = target.GetPosX() - GetPosX();
    const double dy = target.GetPosY() - GetPosY();
    const double distance = std::sqrt(dx * dx + dy * dy);
    if (distance > m_ability->GetRange())
        throw TargetOutOfRange{ distance, m_ability->GetRange() };

    if (m_ability->GetName() == m_lastAbilityName)
        throw SameAbilityTwice{ m_ability->GetName() };

    const int cost = m_ability->GetManaCost();
    if (m_mana < cost)
        throw NotEnoughMana{ m_mana, cost };

    m_mana -= cost;
    m_ability->Apply(*effectTarget);
    SpendActionPoint();
    m_lastAbilityName = m_ability->GetName();

    std::cout << Describe() << " применяет «" << m_ability->GetName()
              << "» на юнита #" << target.GetId() << '\n';
}

void Mage::RestoreMana()
{
    m_mana = std::min(m_mana + 20, m_maxMana);
}

std::string Mage::Describe() const
{
    const std::string side{ ToString(GetSide()) };
    return "#" + std::to_string(GetId()) + " Маг (" + side + ")";
}

std::unique_ptr<BaseUnit> Mage::Clone() const
{
    return std::make_unique<Mage>(*this);
}

}  // namespace tbs