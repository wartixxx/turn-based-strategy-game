#pragma once

#include "unitSpawn.hpp"

#include <vector>

namespace tbs
{

class Battle;
class Squad;

class Level
{
private:
    int m_fieldSize{};
    int m_difficulty{};
    std::vector<UnitSpawn> m_spawns{};

public:
    Level(int fieldSize, int difficulty, std::vector<UnitSpawn> spawns);

    [[nodiscard]] int GetFieldSize() const;
    [[nodiscard]] int GetDifficulty() const;
    [[nodiscard]] const std::vector<UnitSpawn>& GetSpawns() const;

    void Setup(Battle& battle) const;
    [[nodiscard]] bool IsVictoryMet(const Squad& enemies) const;
};

}  // namespace tbs