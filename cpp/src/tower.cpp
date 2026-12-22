#include "tower.hpp"

#include "baseHero.hpp"
#include "squad.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <utility>

namespace tbs
{

Tower::Tower(int x, int y, std::weak_ptr<Field> field, Side side)
    : BaseUnit(100, 30, 4.0, x, y, std::move(field), side)
{
    std::cout << "Tower создан\n";
}

Tower::Tower(const Tower& other) : BaseUnit(other)
{
    std::cout << "Tower(копия)\n";
}

Tower::Tower(Tower&& other) noexcept : BaseUnit(std::move(other))
{
    std::cout << "Tower(перемещение)\n";
}

Tower& Tower::operator=(const Tower& other)
{
    if (this == &other)
        return *this;
    BaseUnit::operator=(other);
    return *this;
}

Tower& Tower::operator=(Tower&& other) noexcept
{
    if (this == &other)
        return *this;
    BaseUnit::operator=(std::move(other));
    return *this;
}

Tower::~Tower() noexcept
{
    std::cout << "Tower уничтожен\n";
}

BaseUnit* Tower::ChooseTarget(const Squad& enemies) const
{
    const auto inRange = [this](const BaseUnit* unit)
    {
        return unit != nullptr
            && unit->IsAlive()
            && IsEnemy(*unit)
            && dynamic_cast<const BaseHero*>(unit) != nullptr
            && IsInRange(unit->GetPosX(), unit->GetPosY());
    };

    auto candidates = enemies.GetUnits()
        | std::views::transform([](const std::unique_ptr<BaseUnit>& unit)
          {
              return unit.get();
          })
        | std::views::filter(inRange);

    const auto distanceSquared = [this](const BaseUnit* unit)
    {
        const int dx = unit->GetPosX() - GetPosX();
        const int dy = unit->GetPosY() - GetPosY();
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
        if (left->GetPosY() != right->GetPosY())
            return left->GetPosY() < right->GetPosY();
        return left->GetPosX() < right->GetPosX();
    };

    const auto best = std::ranges::min_element(candidates, closer);
    return best == candidates.end() ? nullptr : *best;
}

std::unique_ptr<BaseUnit> Tower::Clone() const
{
    return std::make_unique<Tower>(*this);
}

std::string Tower::Describe() const
{
    const std::string side{ ToString(GetSide()) };
    return "#" + std::to_string(GetId()) + " Башня (" + side + ")";
}

}  //namespace tbs