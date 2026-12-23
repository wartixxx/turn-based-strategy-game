package tbs;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.OptionalInt;
import java.util.Random;
import java.util.StringJoiner;
import java.util.stream.IntStream;

public class TurnQueue
{
    private final List<Integer> order = new ArrayList<>();
    private int nextIndex;
    private Integer currentId;
    private int seed;
    private Squad players;
    private Squad enemies;

    public void build(Squad players, Squad enemies, int seed)
    {
        if (players == null || enemies == null)
            throw new IllegalArgumentException("squads must not be null");

        order.clear();
        players.getUnits().stream().map(BaseUnit::getId).forEach(order::add);
        enemies.getUnits().stream().map(BaseUnit::getId).forEach(order::add);

        if (order.isEmpty())
            throw new IllegalArgumentException("TurnQueue::build: squads have no units");

        this.players = players;
        this.enemies = enemies;
        this.seed = seed;

        Collections.shuffle(order, new Random(seed));
        nextIndex = 0;
        currentId = null;
    }

    private BaseUnit resolve(int id)
    {
        BaseUnit unit = players != null ? players.find(id) : null;
        if (unit != null)
            return unit;
        return enemies != null ? enemies.find(id) : null;
    }

    private boolean isAlive(int id)
    {
        BaseUnit unit = resolve(id);
        return unit != null && unit.isAlive();
    }

    private boolean isDead(int id)
    {
        return !isAlive(id);
    }

    private OptionalInt findAliveIndex(int start)
    {
        if (order.isEmpty())
            return OptionalInt.empty();

        return IntStream.range(0, order.size())
                .map(offset -> (start + offset) % order.size())
                .filter(index -> isAlive(order.get(index)))
                .findFirst();
    }

    public BaseUnit next()
    {
        OptionalInt index = findAliveIndex(nextIndex);
        if (index.isEmpty())
        {
            currentId = null;
            return null;
        }

        currentId = order.get(index.getAsInt());
        nextIndex = (index.getAsInt() + 1) % order.size();
        return resolve(currentId);
    }

    public void skipDead()
    {
        if (order.isEmpty())
            return;

        int cursor = nextIndex;
        int removedBeforeCursor = (int) order.subList(0, cursor).stream()
                .filter(this::isDead)
                .count();
        order.removeIf(this::isDead);

        if (order.isEmpty())
        {
            nextIndex = 0;
            return;
        }
        nextIndex = (nextIndex - removedBeforeCursor) % order.size();
    }

    public void remove(BaseUnit unit)
    {
        if (unit == null)
            return;

        int id = unit.getId();
        int index = order.indexOf(id);
        if (index < 0)
            return;

        if (currentId != null && currentId == id)
            currentId = null;

        order.remove(index);

        if (order.isEmpty())
        {
            nextIndex = 0;
            return;
        }
        if (index < nextIndex)
            --nextIndex;
        nextIndex %= order.size();
    }

    public List<Integer> getOrder()
    {
        return Collections.unmodifiableList(order);
    }

    public String getUpcomingTurns()
    {
        return getUpcomingTurns(5);
    }

    public String getUpcomingTurns(int count)
    {
        if (count <= 0)
            return "";

        StringJoiner result = new StringJoiner(" -> ");
        int remaining = count;

        if (currentId != null)
        {
            boolean inQueue = order.contains(currentId);
            BaseUnit current = resolve(currentId);
            if (inQueue && current != null && current.isAlive())
            {
                result.add(current.describe());
                --remaining;
            }
        }

        int cursor = nextIndex;
        while (remaining > 0)
        {
            OptionalInt index = findAliveIndex(cursor);
            if (index.isEmpty())
                break;

            BaseUnit unit = resolve(order.get(index.getAsInt()));
            if (unit != null)
                result.add(unit.describe());
            cursor = (index.getAsInt() + 1) % order.size();
            --remaining;
        }

        return result.length() == 0 ? "нет живых" : result.toString();
    }
}
