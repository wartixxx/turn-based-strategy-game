#include "tower.hpp"

#include <iostream>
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

std::unique_ptr<BaseUnit> Tower::Clone() const
{
    return std::make_unique<Tower>(*this);
}

std::string Tower::Describe() const
{
    const std::string side = (GetSide() == Side::ePlayer) ? "игрок" : "враг";
    return "Башня #" + std::to_string(GetId()) + " [" + side + "]"   + ": HP " + std::to_string(GetHealth()) + "/" + std::to_string(GetMaxHealth()) + ", урон " + std::to_string(GetAttackDamage()) + ", неподвижна";
}

}  //namespace tbs