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

    public void setup(Battle battle)
    {
        battle.initialize(fieldSize);

        for (UnitSpawn spawn : spawns)
        {
            Position pos = new Position(spawn.x(), spawn.y());
            if (!battle.getField().isFree(pos))
                throw new GameException("клетка (" + spawn.x() + ", "
                        + spawn.y() + ") уже занята");

            Squad squad = spawn.side() == Side.PLAYER
                    ? battle.getPlayers()
                    : battle.getEnemies();

            switch (spawn.kind())
            {
                case WARRIOR -> squad.createWarrior(spawn.x(), spawn.y());
                case ARCHER -> squad.createArcher(spawn.x(), spawn.y());
                case MAGE -> squad.createMage(spawn.x(), spawn.y());
                case TOWER -> squad.createTower(spawn.x(), spawn.y());
            }
        }

        battle.getQueue().build(battle.getPlayers(), battle.getEnemies(), battle.getSeed());
    }

    public boolean isVictoryMet(Squad enemies)
    {
        return !enemies.hasAliveUnits();
    }
}
