package tbs;

public final class FreezeAbility extends BaseAbility
{
    private static final int DAMAGE = 40;

    public FreezeAbility()
    {
        super("Обморожение", 60, 3.0, false);
    }

    @Override
    public void apply(EffectTarget target)
    {
        target.takeSpellDamage(DAMAGE);
        target.addEffect(EffectType.ROOTS, 1, 0);
    }

    @Override
    public Ability copy()
    {
        return new FreezeAbility();
    }
}