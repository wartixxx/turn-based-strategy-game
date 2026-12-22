#include "level.hpp"

#include "battle.hpp"
#include "field.hpp"
#include "gameError.hpp"
#include "position.hpp"
#include "side.hpp"
#include "squad.hpp"
#include "turnQueue.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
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

void Level::Setup(Battle& battle) const
{
    battle.Initialize(m_fieldSize);

    for (const UnitSpawn& spawn : m_spawns)
    {
        const Position pos{ spawn.m_x, spawn.m_y };
        if (!battle.GetField().IsFree(pos))
        {
            throw GameError{ "клетка (" + std::to_string(spawn.m_x) + ", "
                + std::to_string(spawn.m_y) + ") уже занята" };
        }

        Squad& squad = spawn.m_side == Side::ePlayer
            ? battle.GetPlayers()
            : battle.GetEnemies();

        switch (spawn.m_kind)
        {
        case UnitKind::eWarrior:
            squad.CreateWarrior(spawn.m_x, spawn.m_y);
            break;
        case UnitKind::eArcher:
            squad.CreateArcher(spawn.m_x, spawn.m_y);
            break;
        case UnitKind::eMage:
            squad.CreateMage(spawn.m_x, spawn.m_y);
            break;
        case UnitKind::eTower:
            squad.CreateTower(spawn.m_x, spawn.m_y);
            break;
        }
    }

    battle.GetQueue().Build(battle.GetPlayers(), battle.GetEnemies(), battle.GetSeed());
}

bool Level::IsVictoryMet(const Squad& enemies) const
{
    return !enemies.HasAliveUnits();
}

}  // namespace tbs