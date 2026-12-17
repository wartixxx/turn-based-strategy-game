package tbs;

public class ActiveEffect
{
    private final EffectType type;
    private final int power;
    private int turnsLeft;

    public ActiveEffect(EffectType type, int turns, int power)
    {
        if (type == null)
            throw new IllegalArgumentException("type must not be null");
        if (turns <= 0)
            throw new IllegalArgumentException("turns must be positive");
        if (power < 0)
            throw new IllegalArgumentException("power must be non-negative");
        this.type = type;
        this.turnsLeft = turns;
        this.power = power;
    }

    public ActiveEffect(ActiveEffect other)
    {
        this(other.type, other.turnsLeft, other.power);
    }

    public EffectType getType() { return type; }
    public int getTurnsLeft() { return turnsLeft; }
    public int getPower() { return power; }

    public void decreaseTurns()
    {
        --turnsLeft;
    }
}