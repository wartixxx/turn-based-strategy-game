#include "warrior.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <memory>

namespace tbs
{

Warrior::Warrior(int x, int y, std::weak_ptr<Field> field, Side side)
    : BaseHero(200, 30, 1.5, x, y, std::move(field), side)
{
    std::cout << "Warrior создан\n";
}

Warrior::~Warrior() noexcept
{
    std::cout << "Warrior уничтожен\n";
}

std::unique_ptr<BaseUnit> Warrior::Clone() const
{
    return std::make_unique<Warrior>(*this);
}

std::string Warrior::Describe() const
{
    const std::string side{ ToString(GetSide()) };
    return "#" + std::to_string(GetId()) + " Воин (" + side + ")";
}

}  // namespace tbs