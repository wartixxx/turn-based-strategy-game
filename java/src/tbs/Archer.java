package tbs;

public final class Archer extends BaseHero
{
    public Archer(int x, int y, Field field, Side side)
    {
        super(150, 20, 4.0, x, y, field, side);
        System.out.println("Archer создан");
    }

    public Archer(Archer other)
    {
        super(other);
        System.out.println("Archer(копия)");
    }

    public static String getKind()
    {
        return "лучник";
    }
    
    @Override
    public Archer copy()
    {
        return new Archer(this);
    }

    @Override
    public String describe()
    {
        return "#" + getId() + " Лучник (" + sideName() + ")";
    }
}