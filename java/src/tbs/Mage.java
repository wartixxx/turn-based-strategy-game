package tbs;

import java.util.List;

public final class Mage extends BaseHero
{
    private static final int MAX_MANA = 150;

    private int mana;
    private Ability ability;
    private String lastAbilityName = "";

    public Mage(int x, int y, Field field, Side side)
    {
        super(100, 10, 3.0, x, y, field, side);
        this.mana = MAX_MANA;
        this.ability = new HealAbility();
        System.out.println("Mage создан");
    }

    public Mage(Mage other)
    {
        super(other);
        this.mana = other.mana;
        this.ability = other.ability.copy();
        this.lastAbilityName = other.lastAbilityName;
        System.out.println("Mage(копия)");
    }

    public static String getKind()
    {
        return "маг";
    }

    @Override
    public Mage copy()
    {
        return new Mage(this);
    }

    public int getMana() { return mana; }
    public int getMaxMana() { return MAX_MANA; }
    public Ability getAbility() { return ability; }

    public String getAbilityName()
    {
        return ability != null ? ability.getName() : "нет";
    }

    @Override
    public void beginTurn()
    {
        super.beginTurn();
        lastAbilityName = "";
    }

    public void selectAbility(Ability ability)
    {
        if (ability == null)
            return;
        System.out.println("Mage #" + getId() + " выбирает способность: " + ability.getName());
        this.ability = ability;
    }

    public static List<Ability> getAvailableAbilities()
    {
        return List.of(
                new HealAbility(),
                new FreezeAbility(),
                new SnakeBiteAbility(),
                new ExplosionAbility(),
                new ElectricChargeAbility());
    }

    public void castActiveAbility(BaseUnit target)
    {
        if (!isAlive())
            throw new HeroCannotActException("маг мёртв");
        if (ability == null)
            throw new GameException("способность не выбрана");

        if (hasEffect(EffectType.STUN))
            throw new HeroCannotActException("оглушён");
        if (hasEffect(EffectType.WEAKNESS))
            throw new HeroCannotActException("бессилен");
        if (getActionPoints() <= 0)
            throw new HeroCannotActException("нет очков действия");

        if (target == null || !target.isAlive())
            throw new InvalidTargetException("цель уже мертва");

        if (!(target instanceof EffectTarget effectTarget))
            throw new InvalidTargetException("юнит #" + target.getId() + " не герой");

        boolean targetIsAlly = !isEnemy(target);
        if (ability.targetsAllies() != targetIsAlly)
            throw new InvalidTargetException("«" + ability.getName()
                    + (ability.targetsAllies()
                            ? "» применяется только к союзникам"
                            : "» применяется только к врагам"));

        int dx = target.getPosX() - getPosX();
        int dy = target.getPosY() - getPosY();
        double distance = Math.sqrt(dx * dx + dy * dy);
        if (distance > ability.getRange())
            throw new TargetOutOfRangeException(distance, ability.getRange());

        if (ability.getName().equals(lastAbilityName))
            throw new SameAbilityTwiceException(ability.getName());

        int cost = ability.getManaCost();
        if (mana < cost)
            throw new NotEnoughManaException(mana, cost);

        mana -= cost;
        ability.apply(effectTarget);
        spendActionPoint();
        lastAbilityName = ability.getName();

        System.out.println(describe() + " применяет «" + ability.getName()
                + "» на юнита #" + target.getId());
    }

    public void restoreMana()
    {
        mana = Math.min(mana + 20, MAX_MANA);
    }

    @Override
    public String describe()
    {
        return "#" + getId() + " Маг (" + sideName() + ")";
    }
}
