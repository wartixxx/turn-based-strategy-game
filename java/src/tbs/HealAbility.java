package tbs;

public final class HealAbility extends BaseAbility
{
    private static final int HEAL_POWER = 60;

    public HealAbility()
    {
        super("Исцеление", 70, 4.0, true);
    }

    @Override
    public void apply(EffectTarget target)
    {
        target.healFromSpell(HEAL_POWER);
        target.clearEffects();
    }

    @Override
    public Ability copy()
    {
        return new HealAbility();
    }
}