package tbs;

import java.util.ArrayList;
import java.util.List;

public class Squad

{
    private final Side side;
    private final Field field;
    private final List<Unit> units = new ArrayList<>();            

    public Squad(Side side, Field field)
    {
        if (field == null)
            throw new IllegalArgumentException("field must not be null");
        if (side == null)
            throw new IllegalArgumentException("side must not be null");
        this.field = field;
        this.side = side;
    }

    public Unit createUnit(int x, int y, int maxHealth, int attackDamage, double attackRange)
    {
        Unit unit = new Unit(maxHealth, attackDamage, attackRange, x, y, field, side);
        units.add(unit);
        return unit;
    }

    public boolean hasAliveUnits()
    {
        return units.stream().anyMatch(u -> u.isAlive());
    }

    public boolean contains(Unit unit)
    {
        return units.contains(unit);
    }

    public List<Unit> getUnits()
    {
        return List.copyOf(units);
    }

}
