#include "position.hpp"

#include <ostream>

namespace tbs
{

Position::Position(int x, int y) noexcept
    : m_x{ x }
    , m_y{ y }
{
}

int Position::GetX() const noexcept
{
    return m_x;
}

int Position::GetY() const noexcept
{
    return m_y;
}

Position& Position::operator+=(const Position& other) noexcept
{
    m_x += other.m_x;
    m_y += other.m_y;
    return *this;
}

bool Position::operator==(const Position& other) const noexcept
{
    return m_x == other.m_x && m_y == other.m_y;
}

std::strong_ordering Position::operator<=>(const Position& other) const noexcept
{
    if (m_y != other.m_y)
        return m_y <=> other.m_y;
    return m_x <=> other.m_x;
}

Position operator+(Position left, const Position& right) noexcept
{
    left += right;
    return left;
}

std::ostream& operator<<(std::ostream& out, const Position& position)
{
    return out << "(" << position.m_x << ", " << position.m_y << ")";
}

}  // namespace tbs