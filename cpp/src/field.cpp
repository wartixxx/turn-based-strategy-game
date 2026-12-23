#include "field.hpp"

#include <algorithm>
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

bool Field::IsFree(const Position& pos) const
{
    return IsInside(pos.GetX(), pos.GetY())
        && std::ranges::find(m_occupied, pos) == m_occupied.end();
}

void Field::Occupy(const Position& pos)
{
    if (!IsFree(pos))
        throw std::invalid_argument("cell must be inside the field and free");
    m_occupied.push_back(pos);
}

void Field::Vacate(const Position& pos)
{
    std::erase(m_occupied, pos);
}

}  // namespace tbs