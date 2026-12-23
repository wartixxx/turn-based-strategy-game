package tbs;

public final class ExplosionAbility extends BaseAbility
{
    private static final int DAMAGE = 30;

    public ExplosionAbility()
    {
        super("Взрыв", 100, 3.0, false);
    }

    @Override
    public void apply(EffectTarget target)
    {
        target.takeSpellDamage(DAMAGE);
        target.addEffect(EffectType.STUN, 1, 0);
    }

    @Override
    public Ability copy()
    {
        return new ExplosionAbility();
    }
}