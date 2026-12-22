package tbs;

import java.util.ArrayList;
import java.util.List;

public abstract class BaseHero extends BaseUnit implements EffectTarget
{
    private final List<ActiveEffect> effects = new ArrayList<>();
    private int movePoints;
    private int actionPoints;

    protected BaseHero(int maxHealth, int attackDamage, double attackRange,
                       int posX, int posY, Field field, Side side)
    {
        super(maxHealth, attackDamage, attackRange, posX, posY, field, side);
        System.out.println("BaseHero создан");
    }

    protected BaseHero(BaseHero other)
    {
        super(other);
        for (ActiveEffect effect : other.effects)
            this.effects.add(new ActiveEffect(effect));
        System.out.println("BaseHero(копия)");
    }

    public boolean moveTo(int x, int y)
    {
        if (!isAlive())
            return false;
        if (hasEffect(EffectType.STUN))
        {
            System.out.println("  оглушение: действие пропущено");
            return false;
        }
        if (hasEffect(EffectType.ROOTS))
        {
            System.out.println("  оковы: перемещение запрещено");
            return false;
        }
        if (movePoints <= 0)
        {
            System.out.println("  нет очков перемещения");
            return false;
        }

        int dx = Math.abs(x - getPosX());
        int dy = Math.abs(y - getPosY());
        boolean adjacent = dx <= 1 && dy <= 1;
        boolean doubleStraight = (dx == 2 && dy == 0) || (dx == 0 && dy == 2);
        if ((dx == 0 && dy == 0) || (!adjacent && !doubleStraight))
        {
            System.out.println("  перемещение возможно на соседнюю клетку или на две клетки прямо");
            return false;
        }

        int cost = ((dx == 1 && dy == 1) || doubleStraight) ? 2 : 1;
        if (movePoints < cost)
        {
            System.out.println("  нет очков перемещения для этого шага");
            return false;
        }

        if (doubleStraight)
        {
            int stepX = Integer.compare(x, getPosX());
            int stepY = Integer.compare(y, getPosY());
            int middleX = getPosX() + stepX;
            int middleY = getPosY() + stepY;
            if (!isCellFree(middleX, middleY))
            {
                System.out.println("  путь заблокирован");
                return false;
            }
        }

        if (!moveInField(x, y))
        {
            System.out.println("  клетка (" + x + ", " + y + ") недоступна");
            return false;
        }

        movePoints -= cost;
        return true;
    }

    public void heal(int amount)
    {
        if (!isAlive())
            return;
        restoreHealth(amount);
    }

    @Override
    public void takeDamage(int damage)
    {
        if (!isAlive())
            return;

        super.takeDamage(damage);
        if (isAlive())
            return;

        System.out.println("  герой #" + getId() + " погиб");
        clearEffects();
    }

    @Override
    public void attack(BaseUnit target)
    {
        if (hasEffect(EffectType.STUN))
            throw new HeroCannotActException("оглушён");
        if (hasEffect(EffectType.WEAKNESS))
            throw new HeroCannotActException("бессилен");
        if (actionPoints <= 0)
            throw new HeroCannotActException("нет очков действия");

        super.attack(target);
        --actionPoints;
    }

    @Override
    public void takeSpellDamage(int damage)
    {
        takeDamage(damage);
    }

    @Override
    public void healFromSpell(int amount)
    {
        if (!isAlive())
            return;
        restoreHealth(amount);
    }

    @Override
    public void addEffect(EffectType type, int turns, int power)
    {
        if (!isAlive())
            return;

        effects.add(new ActiveEffect(type, turns, power));
        System.out.println(" эффект: " + type.getDisplayName() + " (" + turns + " х.)");
    }

    @Override
    public void clearEffects()
    {
        if (effects.isEmpty())
            return;
        effects.clear();
        System.out.println("  все эффекты сняты");
    }

    @Override
    public boolean hasEffect(EffectType type)
    {
        return effects.stream().anyMatch(effect -> effect.getType() == type);
    }

    public void beginTurn()
    {
        movePoints = 2;
        actionPoints = 1;

        if (!isAlive() || effects.isEmpty())
            return;

        System.out.println("  начало хода героя #" + getId() + ":");

        effects.forEach(effect ->
        {
            if (effect.getType() != EffectType.POISON)
                return;

            int damage = Math.min(effect.getPower(), getHealth() - 1);
            if (damage > 0)
            {
                takeDamage(damage);
                System.out.println(" отравление: -" + damage + " HP");
            }
            else
            {
                System.out.println(" отравление: HP не опускается ниже 1");
            }
        });
    }

    public void endTurn()
    {
        movePoints = 0;
        actionPoints = 0;

        if (effects.isEmpty())
            return;

        effects.forEach(effect ->
        {
            effect.decreaseTurns();
            if (effect.getTurnsLeft() <= 0)
                System.out.println("  эффект " + effect.getType().getDisplayName()
                        + " закончился");
        });

        effects.removeIf(effect -> effect.getTurnsLeft() <= 0);
    }

    public int getMovePoints()
    {
        return movePoints;
    }

    public int getActionPoints()
    {
        return actionPoints;
    }

    public List<ActiveEffect> getEffects()
    {
        return List.copyOf(effects);
    }

    protected void spendActionPoint()
    {
        if (actionPoints <= 0)
            throw new HeroCannotActException("нет очков действия");
        --actionPoints;
    }

    @Override
    public abstract BaseUnit copy();
}
