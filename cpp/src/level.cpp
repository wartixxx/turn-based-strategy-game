#include "level.hpp"

#include "squad.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

namespace tbs
{

Level::Level(int fieldSize, int difficulty, std::vector<UnitSpawn> spawns)
    : m_fieldSize{ fieldSize }
    , m_difficulty{ difficulty }
    , m_spawns{ std::move(spawns) }
{
    if (fieldSize <= 0)
        throw std::invalid_argument("field size must be positive");
    if (difficulty < 0)
        throw std::invalid_argument("difficulty must be non-negative");
    if (m_spawns.empty())
        throw std::invalid_argument("level must have at least one spawn");

    const bool outside = std::ranges::any_of(m_spawns, [fieldSize](const UnitSpawn& spawn)
    {
        return spawn.m_x < 0 || spawn.m_x >= fieldSize
            || spawn.m_y < 0 || spawn.m_y >= fieldSize;
    });
    if (outside)
        throw std::invalid_argument("spawn position is outside the field");
}

int Level::GetFieldSize() const
{
    return m_fieldSize;
}

int Level::GetDifficulty() const
{
    return m_difficulty;
}

const std::vector<UnitSpawn>& Level::GetSpawns() const
{
    return m_spawns;
}

bool Level::IsVictoryMet(const Squad& enemies) const
{
    return !enemies.HasAliveUnits();
}

}  // namespace tbs