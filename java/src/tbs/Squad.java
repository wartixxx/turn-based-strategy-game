package tbs;

import java.util.ArrayList;
import java.util.List;

public class Squad
{
    private final Side side;
    private final Field field;
    private final List<BaseUnit> units = new ArrayList<>();

    public Squad(Side side, Field field)
    {
        if (field == null)
            throw new IllegalArgumentException("field must not be null");
        if (side == null)
            throw new IllegalArgumentException("side must not be null");
        this.field = field;
        this.side = side;
    }

    public Warrior createWarrior(int x, int y)
    {
        Warrior unit = new Warrior(x, y, field, side);
        units.add(unit);
        return unit;
    }

    public Archer createArcher(int x, int y)
    {
        Archer unit = new Archer(x, y, field, side);
        units.add(unit);
        return unit;
    }

    public Mage createMage(int x, int y)
    {
        Mage unit = new Mage(x, y, field, side);
        units.add(unit);
        return unit;
    }

    public Tower createTower(int x, int y)
    {
        Tower unit = new Tower(x, y, field, side);
        units.add(unit);
        return unit;
    }

    public boolean hasAliveUnits()
    {
        return units.stream().anyMatch(BaseUnit::isAlive);
    }

    public boolean contains(BaseUnit unit)
    {
        return units.contains(unit);
    }

    public BaseUnit find(int id)
    {
        for (BaseUnit unit : units)
        {
            if (unit.getId() == id)
                return unit;
        }
        return null;
    }

    public BaseUnit find(Position pos)
    {
        for (BaseUnit unit : units)
        {
            if (unit.getPosition().equals(pos))
                return unit;
        }
        return null;
    }

    public List<BaseUnit> getUnits()
    {
        return List.copyOf(units);
    }
}