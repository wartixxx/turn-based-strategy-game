#include "squad.hpp"

#include "field.hpp"
#include "baseUnit.hpp"
#include "archer.hpp"
#include "warrior.hpp"
#include "tower.hpp"
#include "mage.hpp"
#include "position.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <memory>
#include <numeric>
#include <ranges>
#include <stdexcept>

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
    return std::ranges::any_of(m_units, [](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->IsAlive();
    });
}

bool Squad::Contains(const BaseUnit* unit) const
{
    return std::ranges::any_of(m_units, [unit](const std::unique_ptr<BaseUnit>& owned)
    {
        return owned.get() == unit;
    });
}

const BaseUnit* Squad::Find(int id) const
{
    const auto found = std::ranges::find_if(m_units, [id](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->GetId() == id;
    });
    return found == m_units.end() ? nullptr : found->get();
}

const BaseUnit* Squad::Find(const Position& pos) const
{
    const auto found = std::ranges::find_if(m_units, [&pos](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->IsAlive() && unit->GetPosition() == pos;
    });
    return found == m_units.end() ? nullptr : found->get();
}

BaseUnit* Squad::Find(int id)
{
    const auto found = std::ranges::find_if(m_units, [id](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->GetId() == id;
    });
    return found == m_units.end() ? nullptr : found->get();
}

BaseUnit* Squad::Find(const Position& pos)
{
    const auto found = std::ranges::find_if(m_units, [&pos](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->IsAlive() && unit->GetPosition() == pos;
    });
    return found == m_units.end() ? nullptr : found->get();
}

std::span<const std::unique_ptr<BaseUnit>> Squad::GetUnits() const
{
    return m_units;
}

const BaseUnit* Squad::FindWeakest() const
{
    auto alive = m_units | std::views::filter([](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->IsAlive();
    });
    const auto end = alive.end();
    const auto found = std::ranges::min_element(alive, {},
        [](const std::unique_ptr<BaseUnit>& unit)
        {
            return unit->GetHealth();
        });
    return found == end ? nullptr : (*found).get();
}

const BaseUnit* Squad::FindStrongest() const
{
    auto alive = m_units | std::views::filter([](const std::unique_ptr<BaseUnit>& unit)
    {
        return unit->IsAlive();
    });
    const auto end = alive.end();
    const auto found = std::ranges::max_element(alive, {},
        [](const std::unique_ptr<BaseUnit>& unit)
        {
            return unit->GetHealth();
        });
    return found == end ? nullptr : (*found).get();
}

std::vector<int> Squad::GetHealths() const
{
    std::vector<int> healths;
    healths.reserve(m_units.size());
    std::ranges::transform(m_units, std::back_inserter(healths),
        [](const std::unique_ptr<BaseUnit>& unit)
        {
            return unit->GetHealth();
        });
    return healths;
}

int TotalHealth(std::span<const std::unique_ptr<BaseUnit>> units)
{
    return std::accumulate(units.begin(), units.end(), 0,
        [](int sum, const std::unique_ptr<BaseUnit>& unit)
        {
            return sum + unit->GetHealth();
        });
}

}  // namespace tbs