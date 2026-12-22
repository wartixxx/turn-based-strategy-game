package tbs;

import java.util.ArrayList;
import java.util.List;

public abstract class BaseHero extends BaseUnit implements EffectTarget
{
    private final List<ActiveEffect> effects = new ArrayList<>();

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
        if (hasEffect(EffectType.ROOTS))
        {
            System.out.println("  оковы: перемещение запрещено");
            return false;
        }
        return moveInField(x, y);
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
        super.takeDamage(damage);
        if (isAlive())
            return;

        System.out.println("  герой #" + getId() + " погиб");
        clearEffects();
    }

    @Override
    public void takeSpellDamage(int damage)
    {
        takeDamage(damage);
    }

    @Override
    public void healFromSpell(int amount)
    {
        restoreHealth(amount);
    }

    @Override
    public void addEffect(EffectType type, int turns, int power)
    {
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
        if (effects.isEmpty())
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

    @Override
    public abstract BaseUnit copy();
}