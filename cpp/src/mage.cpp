#include "mage.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace tbs
{

Mage::Mage(int x, int y, std::weak_ptr<Field> field, Side side)
    : BaseHero(100, 10, 3.0, x, y, std::move(field), side)
    , m_mana{ 150 }
    , m_maxMana{ 150 }
    , m_spell{ std::make_unique<Spell>("Исцеление", 50, 40) }
{
    std::cout << "Mage создан\n";
}

Mage::Mage(const Mage& other)
    : BaseHero(other)
    , m_mana{ other.m_mana }
    , m_maxMana{ other.m_maxMana }
    , m_spell{ other.m_spell ? std::make_unique<Spell>(*other.m_spell) : nullptr }
{
    std::cout << "Mage(копия, глубокое копирование заклинания)\n";
}

Mage::Mage(Mage&& other) noexcept
    : BaseHero(std::move(other))
    , m_mana{ other.m_mana }
    , m_maxMana{ other.m_maxMana }
    , m_spell{ std::move(other.m_spell) }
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
    m_spell = other.m_spell ? std::make_unique<Spell>(*other.m_spell) : nullptr;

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
    m_spell = std::move(other.m_spell);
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

std::string Mage::GetSpellName() const
{
    return m_spell ? m_spell->GetName() : std::string{ "нет" };
}

bool Mage::CastHeal(BaseHero& target)
{
    if (!IsAlive() || !m_spell)
        return false;
    if (!target.IsAlive())
        return false;
    if (IsEnemy(target))
        return false;

    const int cost = m_spell->GetManaCost();
    if (m_mana < cost)
        return false;

    m_mana -= cost;
    target.Heal(m_spell->GetPower());

    std::cout << "Mage #" << GetId() << " лечит героя #" << target.GetId()
              << " на " << m_spell->GetPower() << " HP\n";
    return true;
}

std::string Mage::Describe() const
{
    return BaseHero::Describe()
         + ", мана " + std::to_string(m_mana) + "/" + std::to_string(m_maxMana)
         + ", заклинание: " + GetSpellName();
}

std::unique_ptr<BaseUnit> Mage::Clone() const
{
    return std::make_unique<Mage>(*this);
}

}  // namespace tbs
