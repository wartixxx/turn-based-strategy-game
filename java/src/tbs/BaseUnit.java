package tbs;

public abstract class BaseUnit implements Comparable<BaseUnit>
{
    private static int nextId = 0;
    private static int createCount = 0;

    private final int id;
    private int health;
    private final int maxHealth;
    private final int attackDamage;
    private final double attackRange;
    private int posX;
    private int posY;
    private final Field field;
    private final Side side;

    protected BaseUnit(int maxHealth, int attackDamage, double attackRange,
                       int posX, int posY, Field field, Side side)
    {
        if (maxHealth <= 0)
            throw new IllegalArgumentException("max health must be positive");
        if (attackDamage < 0)
            throw new IllegalArgumentException("attack damage must be non-negative");
        if (attackRange <= 0.0)
            throw new IllegalArgumentException("attack range must be positive");
        if (field == null)
            throw new IllegalArgumentException("field must not be null");
        if (!field.isInside(posX, posY))
            throw new IllegalArgumentException("position is outside the field");
        if (side == null)
            throw new IllegalArgumentException("side must not be null");

        this.id = ++nextId;
        this.health = maxHealth;
        this.maxHealth = maxHealth;
        this.attackDamage = attackDamage;
        this.attackRange = attackRange;
        this.posX = posX;
        this.posY = posY;
        this.field = field;
        this.side = side;
        field.occupy(new Position(posX, posY));
        ++createCount;
        System.out.println("BaseUnit создан, id=" + id);
    }

    protected BaseUnit(BaseUnit other)
    {
        if (other == null)
            throw new IllegalArgumentException("other must not be null");

        this.id = ++nextId;
        this.health = other.health;
        this.maxHealth = other.maxHealth;
        this.attackDamage = other.attackDamage;
        this.attackRange = other.attackRange;
        this.posX = other.posX;
        this.posY = other.posY;
        this.field = other.field;
        this.side = other.side;
        ++createCount;
        System.out.println("BaseUnit копирован, id=" + id + " из id=" + other.id);
    }

    protected String sideName()
    {
        return side.getDisplayName();
    }

    protected boolean moveInField(int x, int y)
    {
        if (field == null)
            return false;

        Position destination = new Position(x, y);
        if (!field.isFree(destination))
            return false;

        field.occupy(destination);
        field.vacate(getPosition());
        posX = x;
        posY = y;
        return true;
    }

    protected boolean isCellFree(int x, int y)
    {
        return field != null && field.isFree(new Position(x, y));
    }

    protected void restoreHealth(int amount)
    {
        if (amount < 0)
            throw new IllegalArgumentException("amount must be non-negative");
        health = Math.min(health + amount, maxHealth);
    }

    public boolean isAlive()
    {
        return health > 0;
    }

    public void takeDamage(int damage)
    {
        if (damage < 0)
            throw new IllegalArgumentException("damage must be non-negative");
        if (!isAlive())
            return;

        health = Math.max(health - damage, 0);
        if (!isAlive())
            field.vacate(getPosition());
    }

    public boolean isInRange(int x, int y)
    {
        return field != null && field.distance(posX, posY, x, y) <= attackRange;
    }

    public boolean canReach(BaseUnit target)
    {
        if (target == null || !isAlive() || !target.isAlive())
            return false;
        return isInRange(target.getPosX(), target.getPosY());
    }

    public void attack(BaseUnit target)
    {
        if (!isAlive())
            throw new GameException("юнит #" + getId() + " мёртв и не может атаковать");
        if (target == null || !target.isAlive())
            throw new InvalidTargetException("цель уже мертва");
        if (!isEnemy(target))
            throw new InvalidTargetException("юнит #" + target.getId() + " не враг");

        if (!canReach(target))
        {
            double distance = field != null
                    ? field.distance(posX, posY, target.getPosX(), target.getPosY())
                    : 0.0;
            throw new TargetOutOfRangeException(distance, attackRange);
        }

        System.out.println(describe() + " атакует " + target.describe()
                + ": урон " + attackDamage);
        target.takeDamage(attackDamage);
    }

    public boolean isEnemy(BaseUnit other)
    {
        return other != null && side != other.side;
    }

    public int getId() { return id; }
    public int getHealth() { return health; }
    public int getMaxHealth() { return maxHealth; }
    public int getAttackDamage() { return attackDamage; }
    public double getAttackRange() { return attackRange; }
    public int getPosX() { return posX; }
    public int getPosY() { return posY; }
    public Position getPosition() { return new Position(posX, posY); }
    public Side getSide() { return side; }

    public static int getCreatedCount()
    {
        return createCount;
    }

    public static void resetIdCounter()
    {
        nextId = 0;
    }

    public static String getKind()
    {
        return "юнит";
    }

    @Override
    public int compareTo(BaseUnit other)
    {
        return Integer.compare(id, other.id);
    }

    public abstract BaseUnit copy();
    public abstract String describe();

    @Override
    public boolean equals(Object o)
    {
        if (this == o)
            return true;
        if (!(o instanceof BaseUnit))
            return false;
        BaseUnit other = (BaseUnit) o;
        return id == other.id;
    }

    @Override
    public int hashCode()
    {
        return Integer.hashCode(id);
    }

    @Override
    public String toString()
    {
        return describe();
    }
}
