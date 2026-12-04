#include "squad.hpp"

#include "field.hpp"
#include "unit.hpp"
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

Squad::~Squad()
{
    m_units.clear();
    std::cout << "Отряд уничтожается\n";
}

Unit& Squad::CreateUnit(int x, int y, int maxHealth, int attackDamage, double attackRange)
{
    m_units.push_back(std::make_unique<Unit>(maxHealth, attackDamage, attackRange, x, y, m_field, m_side));
    return *m_units.back();
}

bool Squad::HasAliveUnits() const
{
    return std::any_of(m_units.begin(), m_units.end(), [](const std::unique_ptr<Unit>& unit) { return unit->IsAlive(); });

}

bool Squad::Contains(const Unit* unit) const
{
    return std::any_of(m_units.begin(), m_units.end(), [unit](const std::unique_ptr<Unit>& owned) { return owned.get() == unit; });
}

const std::vector<std::unique_ptr<Unit>>& Squad::GetUnits() const
{
    return m_units;
}

}  //namespace tbs
