#include "field.hpp"

#include "baseUnit.hpp"
#include "squad.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace tbs
{

Field::Field(int size)
    : m_size{ size }
{
    if (size <= 0)
        throw std::invalid_argument("size must be positive");
}

Field::~Field() noexcept
{
    std::cout << "Field уничтожается\n";
}

int Field::GetSize() const
{
    return m_size;
}

bool Field::IsInside(int x, int y) const
{
    return x >= 0 && x < m_size && y >= 0 && y < m_size;
}

double Field::Distance(int x1, int y1, int x2, int y2) const
{
    const int x = x2 - x1;
    const int y = y2 - y1;
    return std::sqrt(x * x + y * y);
}

bool Field::IsFree(const Position& pos, const Squad& players, const Squad& enemies) const
{
    if (!IsInside(pos.GetX(), pos.GetY()))
        return false;

    const auto occupied = [&pos](const Squad& squad)
    {
        const BaseUnit* unit = squad.Find(pos);
        return unit != nullptr && unit->IsAlive();
    };

    return !occupied(players) && !occupied(enemies);
}

}  // namespace tbs