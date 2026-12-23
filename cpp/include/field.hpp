#pragma once

#include "position.hpp"

#include <vector>

namespace tbs
{

class Field
{
private:
    int m_size{};
    std::vector<Position> m_occupied{};

public:
    explicit Field(int size);
    ~Field() noexcept;

    [[nodiscard]] int GetSize() const;
    [[nodiscard]] bool IsInside(int x, int y) const;
    [[nodiscard]] double Distance(int x1, int y1, int x2, int y2) const;

    [[nodiscard]] bool IsFree(const Position& pos) const;
    void Occupy(const Position& pos);
    void Vacate(const Position& pos);
};

}  // namespace tbs