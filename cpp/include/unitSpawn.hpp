#pragma once

#include "side.hpp"

namespace tbs
{

enum class UnitKind
{
    eWarrior,
    eArcher,
    eMage,
    eTower,
};

struct UnitSpawn
{
    Side m_side{};
    UnitKind m_kind{};
    int m_x{};
    int m_y{};
};

}  // namespace tbs