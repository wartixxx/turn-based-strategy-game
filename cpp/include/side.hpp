#pragma once

#include <array>
#include <string_view>
#include <cstddef>

namespace tbs
{

enum class Side
{
    ePlayer,
    eEnemy,
};

inline constexpr std::array SIDE_NAMES
{
    std::string_view{ "игрок" },
    std::string_view{ "враг" }
};

[[nodiscard]] inline std::string_view ToString(Side side)
{
    return SIDE_NAMES[static_cast<std::size_t>(side)];
}

}  //namespace tbs