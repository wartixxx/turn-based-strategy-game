package tbs;

public final class Warrior extends BaseHero
{
    public Warrior(int x, int y, Field field, Side side)
    {
        super(200, 30, 1.5, x, y, field, side);
        System.out.println("Warrior создан");
    }

    public Warrior(Warrior other)
    {
        super(other);
        System.out.println("Warrior(копия)");
    }

     public static String getKind()
    {
        return "воин";
    }
    
    @Override
    public Warrior copy()
    {
        return new Warrior(this);
    }

    @Override
    public String describe()
    {
        return "#" + getId() + " Воин (" + sideName() + ")";
    }
}