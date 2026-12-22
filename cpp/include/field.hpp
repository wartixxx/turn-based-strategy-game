#pragma once

#include "position.hpp"

namespace tbs
{

class Squad;

class Field
{
private:
    int m_size{};

public:
    explicit Field(int size);
    ~Field() noexcept;

    [[nodiscard]] int GetSize() const;
    [[nodiscard]] bool IsInside(int x, int y) const;
    [[nodiscard]] double Distance(int x1, int y1, int x2, int y2) const;
    [[nodiscard]] bool IsFree(const Position& pos, const Squad& players, const Squad& enemies) const;
};

}  // namespace tbs
