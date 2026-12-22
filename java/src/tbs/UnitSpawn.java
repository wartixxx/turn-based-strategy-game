package tbs;

public record UnitSpawn(Side side, UnitKind kind, int x, int y)
{
    public UnitSpawn
    {
        if (side == null)
            throw new IllegalArgumentException("side must not be null");
        if (kind == null)
            throw new IllegalArgumentException("kind must not be null");
    }
}
