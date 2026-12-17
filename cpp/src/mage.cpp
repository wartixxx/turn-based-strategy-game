#include "mage.hpp"
#include "healAbility.hpp"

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

Mage::~Mage()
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

void Mage::SelectAbility(std::unique_ptr<IAbility> ability)
{
    if (!ability)
        return;

    std::cout << "Mage #" << GetId() << " выбирает способность: " << ability->GetName() << '\n';
    m_ability = std::move(ability);
}

bool Mage::CastActiveAbility(BaseUnit &target)
{
    if (!IsAlive() || !m_ability)
        return false;

    if (HasEffect(EffectType::eStun))
    {
        std::cout << "Mage #" << GetId() << " оглушён и не может действовать\n";
        return false;
    }
    if (HasEffect(EffectType::eWeakness))
    {
        std::cout << "Mage #" << GetId() << " бессилен и не может применять способности\n";
        return false;
    }

    if (!target.IsAlive())
    {
        std::cout << "Цель уже мертва\n";
        return false;
    }

    auto* effectTarget = dynamic_cast<IEffectTarget*>(&target);
    if (!effectTarget)
    {
        std::cout << "Юнит #" << target.GetId() << " не может быть целью способности\n";
        return false;
    }

    const bool targetIsAlly = !IsEnemy(target);
    if (m_ability->TargetsAllies() != targetIsAlly)
    {
        std::cout << "Способность «" << m_ability->GetName()
                  << (m_ability->TargetsAllies()
                          ? "» применяется только к союзникам\n"
                          : "» применяется только к врагам\n");
        return false;
    }

    const double dx = target.GetPosX() - GetPosX();
    const double dy = target.GetPosY() - GetPosY();
    const double distance = std::sqrt(dx * dx + dy * dy);
    if (distance > m_ability->GetRange())
    {
        std::cout << "Цель вне дальности способности: " << distance
                  << " > " << m_ability->GetRange() << '\n';
        return false;
    }

    if (m_ability->GetName() == m_lastAbilityName)
    {
        std::cout << "Нельзя применять «" << m_ability->GetName()
                  << "» дважды подряд\n";
        return false;
    }

    const int cost = m_ability->GetManaCost();
    if (m_mana < cost)
    {
        std::cout << "Недостаточно маны: " << m_mana << " < " << cost << '\n';
        return false;
    }

    m_mana -= cost;
    m_ability->Apply(*effectTarget);
    m_lastAbilityName = m_ability->GetName();

    std::cout << "Mage #" << GetId() << " применяет «" << m_ability->GetName()
              << "» на юнита #" << target.GetId() << '\n';
    return true;
}

void Mage::RestoreMana()
{
    m_mana = std::min(m_mana + 20, m_maxMana);
}

std::string Mage::Describe() const
{
    return BaseHero::Describe()
         + ", мана " + std::to_string(m_mana) + "/" + std::to_string(m_maxMana)
         + ", способность: " + GetAbilityName();
}

std::unique_ptr<BaseUnit> Mage::Clone() const
{
    return std::make_unique<Mage>(*this);
}

}  // namespace tbs
