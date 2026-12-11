package tbs;

public abstract class BaseHero extends BaseUnit
{
    protected BaseHero(int maxHealth, int attackDamage, double attackRange,
                       int posX, int posY, Field field, Side side)
    {
        super(maxHealth, attackDamage, attackRange, posX, posY, field, side);
        System.out.println("BaseHero создан");
    }

    protected BaseHero(BaseHero other)
    {
        super(other);
        System.out.println("BaseHero(копия)");
    }

    public boolean moveTo(int x, int y)
    {
        if (!isAlive())
            return false;
        return moveInField(x, y);
    }

    public void heal(int amount)
    {
        if (!isAlive())
            return;
        restoreHealth(amount);
    }

    @Override
    public String describe()
    {
        return commonInfo() + ", урон " + getAttackDamage()
             + ", дальность " + getAttackRange();
    }

    @Override
    public abstract BaseUnit copy();
}