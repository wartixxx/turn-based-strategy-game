package tbs;

public class Unit
{
    private int health;
    private final int maxHealth;
    private int attackDamage;
    private double attackRange;
    private int posX;
    private int posY;
    private final Field field;
    private final Side side;

    public Unit(int maxHealth, int attackDamage, double attackRange, int posX, int posY, Field field, Side side)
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

        this.maxHealth = maxHealth;
        this.health = maxHealth;
        this.attackDamage = attackDamage;
        this.attackRange = attackRange;
        this.posX = posX;
        this.posY = posY;
        this.field = field;
        this.side = side;
    }

    public boolean isAlive()
    {
        return health > 0;
    }

    public void heal(int amount)
    {
        if (amount < 0)
            throw new IllegalArgumentException("heal amount must be non-negative");
        health = Math.min(health + amount, maxHealth);
    }

    public void takeDamage(int damage)
    {
        if (damage < 0)
            throw new IllegalArgumentException("damage must be non-negative");
        health = Math.max(health - damage, 0);
    }

    public boolean moveTo(int x, int y)
    {
        if (!field.isInside(x, y))
            return false;
        posX = x;
        posY = y;
        return true;
    }

    public boolean isInRange(int x, int y)
    {
        return field.distance(posX, posY, x, y) <= attackRange;
    }

    public boolean isEnemy(Unit other)
    {
        return side != other.side;
    }

    public int getHealth()
    {
        return health;
    }

    public int getMaxHealth()
    {
        return maxHealth;
    }

    public int getAttackDamage()
    {
        return attackDamage;
    }

    public double getAttackRange()
    {
        return attackRange;
    }

    public int getPosX()
    {
        return posX;
    }

    public int getPosY()
    {
        return posY;
    }

    public Side getSide()
    {
        return side;
    }

    @Override
    public String toString()
    {
        return "Unit[" + side + " HP " + health + "/" + maxHealth +" at (" + posX + ", " + posY + ")]";
    }


}