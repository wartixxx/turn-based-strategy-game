package tbs;

public final class ElectricChargeAbility extends BaseAbility
{
    private static final int DAMAGE = 40;

    public ElectricChargeAbility()
    {
        super("Электрический заряд", 50, 3.0, false);
    }

    @Override
    public void apply(EffectTarget target)
    {
        target.takeSpellDamage(DAMAGE);
        target.addEffect(EffectType.WEAKNESS, 1, 0);
    }

    @Override
    public Ability copy()
    {
        return new ElectricChargeAbility();
    }
}