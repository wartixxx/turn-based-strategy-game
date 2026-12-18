package tbs;

public abstract class BaseAbility implements Ability
{
    private final String name;
    private final int manaCost;
    private final double range;
    private final boolean targetsAllies;

    protected BaseAbility(String name, int manaCost, double range, boolean targetsAllies)
    {
        if (name == null || name.isBlank())
            throw new IllegalArgumentException("name must not be blank");
        if (manaCost < 0)
            throw new IllegalArgumentException("mana cost must be non-negative");
        if (range <= 0.0)
            throw new IllegalArgumentException("range must be positive");
        this.name = name;
        this.manaCost = manaCost;
        this.range = range;
        this.targetsAllies = targetsAllies;
    }

    protected BaseAbility(BaseAbility other)
    {
        this(other.name, other.manaCost, other.range, other.targetsAllies);
    }

    @Override
    public String getName()
    {
        return name;
    }

    @Override
    public int getManaCost()
    {
        return manaCost;
    }

    @Override
    public double getRange()
    {
        return range;
    }

    @Override
    public boolean targetsAllies()
    {
        return targetsAllies;
    }
}