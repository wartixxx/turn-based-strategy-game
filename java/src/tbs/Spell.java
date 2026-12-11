package tbs;

public final class Spell
{
    private final String name;
    private final int manaCost;
    private int power;

    public Spell(String name, int manaCost, int power)
    {
        if (name == null || name.isBlank())
            throw new IllegalArgumentException("name must not be blank");
        if (manaCost < 0)
            throw new IllegalArgumentException("mana cost must be non-negative");
        if (power < 0)
            throw new IllegalArgumentException("power must be non-negative");
        this.name = name;
        this.manaCost = manaCost;
        this.power = power;
    }

    public Spell(Spell other)
    {
        this(other.name, other.manaCost, other.power);
    }

    public Spell copy()
    {
        return new Spell(this);
    }

    public String getName() { return name; }
    public int getManaCost() { return manaCost; }
    public int getPower() { return power; }

    public void setPower(int power)
    {
        if (power < 0)
            throw new IllegalArgumentException("power must be non-negative");
        this.power = power;
    }

    @Override
    public String toString()
    {
        return name + " (сила " + power + ", цена " + manaCost + ")";
    }
}