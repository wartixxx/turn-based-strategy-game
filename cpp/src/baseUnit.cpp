#include "baseUnit.hpp"
#include "field.hpp"
#include "gameError.hpp"
#include "position.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace tbs
{

int BaseUnit::s_nextId = 0;
int BaseUnit::s_createCount = 0;

BaseUnit::BaseUnit()
    : m_id{ ++s_nextId }
    , m_health{ 1 }
    , m_maxHealth{ 1 }
    , m_attackDamage{ 0 }
    , m_attackRange{ 1.0 }
    , m_posX{ 0 }
    , m_posY{ 0 }
    , m_field{}
    , m_side{ Side::ePlayer }
{
    ++s_createCount;
    std::cout << "BaseUnit() по умолчанию, id =" << m_id << "\n";
}

BaseUnit::BaseUnit(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side)
    : m_id{ ++s_nextId }
    , m_health{ maxHealth }
    , m_maxHealth{ maxHealth }
    , m_attackDamage{ attackDamage }
    , m_attackRange{ attackRange }
    , m_posX{ posX }
    , m_posY{ posY }
    , m_field{ field }
    , m_side{ side }
{
    if (maxHealth <= 0)
        throw std::invalid_argument("max health must be positive");
    if (attackDamage < 0)
        throw std::invalid_argument("attack damage must be non-negative");
    if (attackRange <= 0.0)
        throw std::invalid_argument("attack range must be positive");

    const auto locked = field.lock();
    if (!locked)
        throw std::invalid_argument("field must not be null");
    if (!locked->IsInside(posX, posY))
        throw std::invalid_argument("position is outside the field");

    locked->Occupy(Position{ posX, posY });

    ++s_createCount;
    std::cout << "BaseUnit создан, id=" << m_id << "\n";
}

BaseUnit::BaseUnit(const BaseUnit& other)
    : m_id{ ++s_nextId }
    , m_health{ other.m_health }
    , m_maxHealth{ other.m_maxHealth }
    , m_attackDamage{ other.m_attackDamage }
    , m_attackRange{ other.m_attackRange }
    , m_posX{ other.m_posX }
    , m_posY{ other.m_posY }
    , m_field{ other.m_field }
    , m_side{ other.m_side }
{
    ++s_createCount;
    std::cout << "BaseUnit копирован, id=" << m_id << " из id=" << other.m_id << "\n";
}

BaseUnit::BaseUnit(BaseUnit&& other) noexcept
    : m_id{ other.m_id }
    , m_health{ other.m_health }
    , m_maxHealth{ other.m_maxHealth }
    , m_attackDamage{ other.m_attackDamage }
    , m_attackRange{ other.m_attackRange }
    , m_posX{ other.m_posX }
    , m_posY{ other.m_posY }
    , m_field{ std::move(other.m_field) }
    , m_side{ other.m_side }
{
    other.m_id = 0;
    other.m_health = 0;

    ++s_createCount;
    std::cout << "BaseUnit перемещен, id=" << m_id << "\n";
}

BaseUnit& BaseUnit::operator=(const BaseUnit& other)
{
    if (this == &other)
        return *this;

    m_health = other.m_health;
    m_maxHealth = other.m_maxHealth;
    m_attackDamage = other.m_attackDamage;
    m_attackRange = other.m_attackRange;
    m_posX = other.m_posX;
    m_posY = other.m_posY;
    m_field = other.m_field;
    m_side = other.m_side;

    std::cout << "BaseUnit::operator=(копия), id=" << m_id << "\n";
    return *this;
}

BaseUnit& BaseUnit::operator=(BaseUnit&& other) noexcept
{
    if (this == &other)
        return *this;

    m_health = other.m_health;
    m_maxHealth = other.m_maxHealth;
    m_attackDamage = other.m_attackDamage;
    m_attackRange = other.m_attackRange;
    m_posX = other.m_posX;
    m_posY = other.m_posY;
    m_field = std::move(other.m_field);
    m_side = other.m_side;

    other.m_id = 0;
    other.m_health = 0;

    std::cout << "BaseUnit::operator=(перемещение), id=" << m_id << "\n";
    return *this;
}

BaseUnit::~BaseUnit() noexcept
{
    std::cout << "BaseUnit уничтожен, id=" << m_id << "\n";
}

bool BaseUnit::MoveInField(int x, int y)
{
    const auto field = m_field.lock();
    if (!field)
        return false;

    const Position destination{ x, y };
    if (!field->IsFree(destination))
        return false;

    field->Occupy(destination);
    field->Vacate(GetPosition());

    m_posX = x;
    m_posY = y;
    return true;
}

bool BaseUnit::IsCellFree(int x, int y) const
{
    const auto field = m_field.lock();
    return field && field->IsFree(Position{ x, y });
}

void BaseUnit::RestoreHealth(int amount)
{
    if (amount < 0)
        throw std::invalid_argument("amount must be non-negative");
    m_health = std::min(m_health + amount, m_maxHealth);
}

bool BaseUnit::IsAlive() const
{
    return m_health > 0;
}

void BaseUnit::TakeDamage(int damage)
{
    if (damage < 0)
        throw std::invalid_argument("damage must be non-negative");
    if (!IsAlive())
        return;

    m_health = std::max(m_health - damage, 0);

    if (!IsAlive())
    {
        if (const auto field = m_field.lock())
            field->Vacate(GetPosition());
    }
}

bool BaseUnit::IsInRange(int x, int y) const
{
    const auto field = m_field.lock();
    if (!field)
        return false;
    return field->Distance(m_posX, m_posY, x, y) <= m_attackRange;
}

bool BaseUnit::CanReach(const BaseUnit& target) const
{
    if (!IsAlive() || !target.IsAlive())
        return false;
    return IsInRange(target.GetPosX(), target.GetPosY());
}

void BaseUnit::Attack(BaseUnit& target)
{
    if (!IsAlive())
        throw GameError{ "юнит #" + std::to_string(GetId()) + " мёртв и не может атаковать" };
    if (!target.IsAlive())
        throw InvalidTarget{ "цель уже мертва" };
    if (!IsEnemy(target))
        throw InvalidTarget{ "юнит #" + std::to_string(target.GetId()) + " не враг" };

    if (!CanReach(target))
    {
        const auto field = m_field.lock();
        const double distance = field
            ? field->Distance(m_posX, m_posY, target.GetPosX(), target.GetPosY())
            : 0.0;
        throw TargetOutOfRange{ distance, m_attackRange };
    }

    std::cout << Describe() << " атакует " << target.Describe()
              << ": урон " << m_attackDamage << '\n';
    target.TakeDamage(m_attackDamage);
}

bool BaseUnit::IsEnemy(const BaseUnit& other) const
{
    return m_side != other.m_side;
}

int BaseUnit::GetId() const
{
    return m_id;
}

int BaseUnit::GetHealth() const
{
    return m_health;
}

int BaseUnit::GetMaxHealth() const
{
    return m_maxHealth;
}

int BaseUnit::GetAttackDamage() const
{
    return m_attackDamage;
}

double BaseUnit::GetAttackRange() const
{
    return m_attackRange;
}

int BaseUnit::GetPosX() const
{
    return m_posX;
}

int BaseUnit::GetPosY() const
{
    return m_posY;
}

Position BaseUnit::GetPosition() const
{
    return Position{ m_posX, m_posY };
}

Side BaseUnit::GetSide() const
{
    return m_side;
}

int BaseUnit::GetCreatedCount()
{
    return s_createCount;
}

void BaseUnit::ResetIdCounter()
{
    s_nextId = 0;
}

std::ostream& operator<<(std::ostream& out, const BaseUnit& unit)
{
    return out << unit.Describe();
}

}  // namespace tbs