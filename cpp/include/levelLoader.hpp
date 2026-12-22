#pragma once

#include "level.hpp"

#include <string>

namespace tbs
{

[[nodiscard]] Level LoadLevel(const std::string& path);

}  // namespace tbs