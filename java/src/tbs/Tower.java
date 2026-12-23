package tbs;

import java.util.Comparator;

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

    public BaseUnit chooseTarget(Squad enemies)
    {
        if (enemies == null)
            return null;

        Comparator<BaseUnit> closer = Comparator
                .comparingInt(this::distanceSquared)
                .thenComparingInt(BaseUnit::getHealth)
                .thenComparingInt(BaseUnit::getPosY)
                .thenComparingInt(BaseUnit::getPosX);

        return enemies.getUnits().stream()
                .filter(this::inRangeHero)
                .min(closer)
                .orElse(null);
    }

    private boolean inRangeHero(BaseUnit unit)
    {
        return unit != null
                && unit.isAlive()
                && isEnemy(unit)
                && unit instanceof BaseHero
                && isInRange(unit.getPosX(), unit.getPosY());
    }

    private int distanceSquared(BaseUnit unit)
    {
        int dx = unit.getPosX() - getPosX();
        int dy = unit.getPosY() - getPosY();
        return dx * dx + dy * dy;
    }
    
    @Override
    public Tower copy()
    {
        return new Tower(this);
    }

    @Override
    public String describe()
    {
        return "#" + getId() + " Башня (" + sideName() + ")";
    }
}