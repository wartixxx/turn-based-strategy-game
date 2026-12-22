package tbs;

import java.util.List;

public class Level
{
    private final int fieldSize;
    private final int difficulty;
    private final List<UnitSpawn> spawns;

    public Level(int fieldSize, int difficulty, List<UnitSpawn> spawns)
    {
        if (fieldSize <= 0)
            throw new IllegalArgumentException("field size must be positive");
        if (difficulty < 0)
            throw new IllegalArgumentException("difficulty must be non-negative");
        if (spawns == null || spawns.isEmpty())
            throw new IllegalArgumentException("level must have at least one spawn");

        boolean outside = spawns.stream().anyMatch(spawn ->
                spawn.x() < 0 || spawn.x() >= fieldSize
                || spawn.y() < 0 || spawn.y() >= fieldSize);
        if (outside)
            throw new IllegalArgumentException("spawn position is outside the field");

        this.fieldSize = fieldSize;
        this.difficulty = difficulty;
        this.spawns = List.copyOf(spawns);
    }

    public int getFieldSize()
    {
        return fieldSize;
    }

    public int getDifficulty()
    {
        return difficulty;
    }

    public List<UnitSpawn> getSpawns()
    {
        return spawns;
    }

    public boolean isVictoryMet(Squad enemies)
    {
        return !enemies.hasAliveUnits();
    }
}
