package tbs;

public final class Tower extends BaseUnit
{
    public Tower(int x, int y, Field field, Side side)
    {
        super(100, 30, 4.0, x, y, field, side);
        System.out.println("Tower создан");
    }

    public Tower(Tower other)
    {
        super(other);
        System.out.println("Tower(копия)");
    }

    public static String getKind()
    {
        return "башня";
    }
    
    @Override
    public Tower copy()
    {
        return new Tower(this);
    }

    @Override
    public String describe()
    {
        return "Башня #" + getId() + " [" + sideName() + "] HP "
             + getHealth() + "/" + getMaxHealth()
             + ", урон " + getAttackDamage() + ", неподвижна";
    }
}