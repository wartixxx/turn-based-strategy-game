package tbs;

import java.util.ArrayList;
import java.util.List;

public class AbilityCatalog<T extends IAbility>
{
    private final List<T> abilities = new ArrayList<>();

    public void add(T ability)
    {
        if (ability == null)
            throw new IllegalArgumentException("ability must not be null");
        abilities.add(ability);
    }

    public int size()
    {
        return abilities.size();
    }

    public T get(int index)
    {
        return abilities.get(index);
    }

    public List<T> releaseAll()
    {
        List<T> released = List.copyOf(abilities);
        abilities.clear();
        return released;
    }

    public <U extends T> void takeAll(AbilityCatalog<U> other)
    {
        for (T ability : other.releaseAll())
            abilities.add(ability);
    }
}