package tbs;

public final class Mage extends BaseHero
{
    private static final int MAX_MANA = 150;

    private int mana;
    private final Spell spell;

    public Mage(int x, int y, Field field, Side side)
    {
        super(100, 10, 3.0, x, y, field, side);
        this.mana = MAX_MANA;
        this.spell = new Spell("Исцеление", 50, 40);
        System.out.println("Mage создан");
    }

    public Mage(Mage other)
    {
        this(other, true);
    }

    private Mage(Mage other, boolean deepCopy)
    {
        super(other);
        this.mana = other.mana;
        this.spell = deepCopy ? other.spell.copy() : other.spell;
        System.out.println(deepCopy ? "Mage(глубокая копия)" : "Mage(поверхностная копия)");
    }

    public Mage shallowCopy()
    {
        return new Mage(this, false);
    }

    @Override
    public Mage copy()
    {
        return new Mage(this, true);
    }

    public int getMana() { return mana; }
    public int getMaxMana() { return MAX_MANA; }
    public Spell getSpell() { return spell; }

    public boolean castHeal(BaseHero target)
    {
        if (!isAlive() || target == null || !target.isAlive())
            return false;
        if (isEnemy(target))
            return false;
        if (mana < spell.getManaCost())
            return false;

        mana -= spell.getManaCost();
        target.heal(spell.getPower());
        System.out.println("Mage #" + getId() + " лечит героя #" + target.getId()
                + " на " + spell.getPower() + " HP");
        return true;
    }

    @Override
    public String describe()
    {
        return super.describe() + ", мана " + mana + "/" + MAX_MANA
             + ", заклинание: " + spell.getName();
    }
}