#pragma once

#include <compare>
#include <iosfwd>

namespace tbs
{

class Position
{
private:
    int m_x{};
    int m_y{};

public:
    Position() = default;
    Position(int x, int y) noexcept;

    [[nodiscard]] int GetX() const noexcept;
    [[nodiscard]] int GetY() const noexcept;

    Position& operator+=(const Position& other) noexcept;

    [[nodiscard]] bool operator==(const Position& other) const noexcept;
    [[nodiscard]] std::strong_ordering operator<=>(const Position& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const Position& position);
};

[[nodiscard]] Position operator+(Position left, const Position& right) noexcept;

}  // namespace tbs