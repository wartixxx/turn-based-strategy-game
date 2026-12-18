#include "squad.hpp"

#include "field.hpp"
#include "baseUnit.hpp"
#include "archer.hpp"
#include "warrior.hpp"
#include "tower.hpp"
#include "mage.hpp"
#include "position.hpp"

#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <memory>

namespace tbs 
{

Squad::Squad(Side side, std::weak_ptr<Field> field)
    : m_side{ side }
    , m_field{ field }
{
    if (field.expired())
        throw std::invalid_argument("field must not be null");
}

Squad::~Squad() noexcept
{
    m_units.clear();
    std::cout << "Отряд уничтожен\n";
}

BaseUnit& Squad::CreateWarrior(int x, int y)
{
    m_units.push_back(std::make_unique<Warrior>(x, y, m_field, m_side));
    return *m_units.back();
}

BaseUnit& Squad::CreateArcher(int x, int y)
{
    m_units.push_back(std::make_unique<Archer>(x, y, m_field, m_side));
    return *m_units.back();
}

BaseUnit& Squad::CreateMage(int x, int y)
{
    m_units.push_back(std::make_unique<Mage>(x, y, m_field, m_side));
    return *m_units.back();
}

BaseUnit& Squad::CreateTower(int x, int y)
{
    m_units.push_back(std::make_unique<Tower>(x, y, m_field, m_side));
    return *m_units.back();
}

bool Squad::HasAliveUnits() const
{
    return std::any_of(m_units.begin(), m_units.end(), [](const std::unique_ptr<BaseUnit>& unit) { return unit->IsAlive(); });
}

bool Squad::Contains(const BaseUnit* unit) const
{
    return std::any_of(m_units.begin(), m_units.end(), [unit](const std::unique_ptr<BaseUnit>& owned) { return owned.get() == unit; });
}

const BaseUnit* Squad::Find(int id) const
{
    for (const auto& unit : m_units)
    {
        if (unit->GetId() == id)
            return unit.get();
    }
    return nullptr;
}

const BaseUnit* Squad::Find(const Position& pos) const
{
    for (const auto& unit : m_units)
    {
        if (unit->GetPosition() == pos)
            return unit.get();
    }
    return nullptr;
}

const std::vector<std::unique_ptr<BaseUnit>>& Squad::GetUnits() const
{
    return m_units;
}

}  // namespace tbs
