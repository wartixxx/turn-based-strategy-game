package tbs;

public final class SnakeBiteAbility extends BaseAbility
{
    private static final int DAMAGE = 10;
    private static final int POISON_DAMAGE = 20;
    private static final int POISON_TURNS = 3;

    public SnakeBiteAbility()
    {
        super("Укус змеи", 50, 3.0, false);
    }

    @Override
    public void apply(EffectTarget target)
    {
        target.takeSpellDamage(DAMAGE);
        target.addEffect(EffectType.POISON, POISON_TURNS, POISON_DAMAGE);
    }

    @Override
    public Ability copy()
    {
        return new SnakeBiteAbility();
    }
}