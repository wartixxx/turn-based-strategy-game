package tbs;

import java.util.Arrays;
import java.util.Comparator;

public class Battle
{
    private Field field;
    private Squad players;
    private Squad enemies;
    private TurnQueue queue = new TurnQueue();
    private Level level;
    private BaseUnit current;
    private final int seed;
    private boolean finished = true;
    private Side winner;

    public Battle(int seed)
    {
        this.seed = seed;
    }

    public void initialize(int fieldSize)
    {
        field = new Field(fieldSize);
        players = new Squad(Side.PLAYER, field);
        enemies = new Squad(Side.ENEMY, field);
        BaseUnit.resetIdCounter();
        queue = new TurnQueue();
        current = null;
        winner = null;
        finished = false;
    }

    public void start(Level level)
    {
        this.level = level;
        finished = false;
        current = null;
        winner = null;
        level.setup(this);
    }

    private Squad alliesOf(Side side)
    {
        return side == Side.PLAYER ? players : enemies;
    }

    private Squad opponentsOf(Side side)
    {
        return side == Side.PLAYER ? enemies : players;
    }

    private static BaseUnit findNearestAlive(Squad squad, BaseUnit from)
    {
        Comparator<BaseUnit> closer = Comparator
                .comparingInt((BaseUnit unit) -> distanceSquared(unit, from))
                .thenComparingInt(BaseUnit::getHealth)
                .thenComparingInt(BaseUnit::getId);

        return squad.getUnits().stream()
                .filter(BaseUnit::isAlive)
                .min(closer)
                .orElse(null);
    }

    private static int distanceSquared(BaseUnit left, BaseUnit right)
    {
        int dx = left.getPosX() - right.getPosX();
        int dy = left.getPosY() - right.getPosY();
        return dx * dx + dy * dy;
    }

    private static int distanceSquared(Position left, BaseUnit right)
    {
        int dx = right.getPosX() - left.getX();
        int dy = right.getPosY() - left.getY();
        return dx * dx + dy * dy;
    }

    private void takeTowerTurn(Tower tower)
    {
        Squad targets = opponentsOf(tower.getSide());
        BaseUnit target = tower.chooseTarget(targets);
        if (target != null)
        {
            System.out.println(tower.describe() + " выбирает цель " + target.describe());
            tower.attack(target);
        }
        else
        {
            System.out.println(tower.describe() + " пропускает ход: целей в радиусе нет");
        }
    }

    private void moveAiToward(BaseHero hero, BaseUnit target)
    {
        Position[] directions = {
                new Position(1, 0),
                new Position(-1, 0),
                new Position(0, 1),
                new Position(0, -1),
                new Position(1, 1),
                new Position(1, -1),
                new Position(-1, 1),
                new Position(-1, -1),
        };

        while (hero.getMovePoints() > 0 && !hero.canReach(target))
        {
            Position currentPos = hero.getPosition();
            Position best = Arrays.stream(directions)
                    .map(currentPos::plus)
                    .filter(pos -> field.isFree(pos))
                    .filter(pos ->
                    {
                        boolean diagonal = pos.getX() != currentPos.getX()
                                && pos.getY() != currentPos.getY();
                        return !diagonal || hero.getMovePoints() >= 2;
                    })
                    .min(Comparator.comparingInt(pos -> distanceSquared(pos, target)))
                    .orElse(null);

            if (best == null || distanceSquared(best, target) >= distanceSquared(currentPos, target))
                break;

            if (!hero.moveTo(best.getX(), best.getY()))
                break;
        }
    }

    private boolean tryAiAbility(Mage mage)
    {
        if (mage.getActionPoints() <= 0)
            return false;
        if (mage.hasEffect(EffectType.WEAKNESS) || mage.hasEffect(EffectType.STUN))
            return false;

        Ability ability = mage.getAbility();
        if (ability == null || mage.getMana() < ability.getManaCost())
            return false;

        Squad candidatesSquad = ability.targetsAllies()
                ? alliesOf(mage.getSide())
                : opponentsOf(mage.getSide());

        BaseUnit best = candidatesSquad.getUnits().stream()
                .filter(unit -> unit.isAlive()
                        && unit instanceof EffectTarget
                        && field.distance(mage.getPosX(), mage.getPosY(),
                                unit.getPosX(), unit.getPosY()) <= ability.getRange()
                        && (!ability.targetsAllies()
                                || unit.getHealth() < unit.getMaxHealth()))
                .min(Comparator
                        .comparingInt(BaseUnit::getHealth)
                        .thenComparingInt(BaseUnit::getId))
                .orElse(null);

        if (best == null)
            return false;

        try
        {
            mage.castActiveAbility(best);
            return true;
        }
        catch (GameException error)
        {
            System.out.println("  способность не применена: " + error.getMessage());
            return false;
        }
    }

    private void takeAiTurn(BaseHero hero)
    {
        BaseUnit target = findNearestAlive(opponentsOf(hero.getSide()), hero);

        System.out.println(hero.describe() + " (компьютер): действует");

        if (target != null)
            moveAiToward(hero, target);

        if (hero.hasEffect(EffectType.WEAKNESS))
        {
            System.out.println("  бессилие: атака и способности недоступны");
            return;
        }

        if (hero instanceof Mage mage && tryAiAbility(mage))
            return;

        if (target == null)
        {
            System.out.println("  целей для атаки нет");
            return;
        }

        if (hero.getActionPoints() > 0 && target.isAlive() && hero.canReach(target))
        {
            hero.attack(target);
            return;
        }

        System.out.println("  " + hero.describe() + " пропускает атаку: цель вне дальности");
    }

    public void nextTurn()
    {
        if (finished)
            return;
        if (level == null || players == null || enemies == null)
            throw new GameException("бой не начат");

        if (current != null)
        {
            if (current instanceof BaseHero hero && hero.isAlive())
            {
                hero.endTurn();
                System.out.println(hero.describe() + " завершает ход");
            }
            current = null;
            queue.skipDead();
            if (checkVictory() != null)
                return;
        }

        BaseUnit unit = queue.next();
        if (unit == null)
        {
            checkVictory();
            finished = true;
            return;
        }

        if (unit instanceof Tower tower)
        {
            takeTowerTurn(tower);
            queue.skipDead();
            checkVictory();
            return;
        }

        if (unit instanceof BaseHero hero)
        {
            hero.beginTurn();
            if (!hero.isAlive())
            {
                queue.skipDead();
                checkVictory();
                return;
            }

            if (hero instanceof Mage mage)
                mage.restoreMana();

            if (hero.hasEffect(EffectType.STUN))
            {
                System.out.println(hero.describe() + " оглушён и пропускает ход");
                hero.endTurn();
                queue.skipDead();
                checkVictory();
                return;
            }

            if (hero.getSide() == Side.ENEMY)
            {
                takeAiTurn(hero);
                hero.endTurn();
                queue.skipDead();
                checkVictory();
                return;
            }

            current = hero;
            System.out.println("Ход: " + hero.describe());
        }
    }

    public Side checkVictory()
    {
        if (finished)
            return winner;
        if (level == null || players == null || enemies == null)
            return null;

        if (level.isVictoryMet(enemies))
        {
            finished = true;
            winner = Side.PLAYER;
            System.out.println("Победа игрока: все вражеские юниты уничтожены");
            return winner;
        }

        if (level.isVictoryMet(players))
        {
            finished = true;
            winner = Side.ENEMY;
            System.out.println("Поражение игрока: все его юниты уничтожены");
            return winner;
        }

        return null;
    }

    public boolean isFinished() { return finished; }
    public Squad getPlayers() { return players; }
    public Squad getEnemies() { return enemies; }
    public Field getField() { return field; }
    public TurnQueue getQueue() { return queue; }
    public BaseUnit getCurrentUnit() { return current; }
    public int getSeed() { return seed; }
    public Level getLevel() { return level; }
    public Side getWinner() { return winner; }
}
