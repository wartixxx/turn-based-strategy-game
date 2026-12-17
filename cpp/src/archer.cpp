#include "archer.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <memory>

namespace tbs
{

Archer::Archer(int x, int y, std::weak_ptr<Field> field, Side side)
    : BaseHero(150, 20, 4.0, x, y, std::move(field), side)
{
    std::cout << "Archer создан\n";
}

Archer::~Archer() noexcept
{
    std::cout << "Archer уничтожен\n";
}

std::unique_ptr<BaseUnit> Archer::Clone() const
{
    return std::make_unique<Archer>(*this);
}

std::string Archer::Describe() const
{
    return BaseHero::Describe() + ", дальний бой";
}

}  // namespace tbs