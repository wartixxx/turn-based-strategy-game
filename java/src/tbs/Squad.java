package tbs;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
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
        return units.stream()
                .filter(unit -> unit.getId() == id)
                .findFirst()
                .orElse(null);
    }

    public BaseUnit find(Position pos)
    {
        return units.stream()
                .filter(unit -> unit.isAlive() && unit.getPosition().equals(pos))
                .findFirst()
                .orElse(null);
    }

    public BaseUnit findWeakest()
    {
        return units.stream()
                .filter(BaseUnit::isAlive)
                .min(Comparator.comparingInt(BaseUnit::getHealth))
                .orElse(null);
    }

    public BaseUnit findStrongest()
    {
        return units.stream()
                .filter(BaseUnit::isAlive)
                .max(Comparator.comparingInt(BaseUnit::getHealth))
                .orElse(null);
    }

    public List<Integer> getHealths()
    {
        return units.stream()
                .map(BaseUnit::getHealth)
                .toList();
    }

    public List<BaseUnit> getUnits()
    {
        return Collections.unmodifiableList(units.subList(0, units.size()));
    }

    public static int totalHealth(List<BaseUnit> units)
    {
        return units.stream().mapToInt(BaseUnit::getHealth).sum();
    }
}