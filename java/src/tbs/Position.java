package tbs;

import java.util.Objects;

public final class Position implements Comparable<Position>
{
    private int x;
    private int y;

    public Position(int x, int y)
    {
        this.x = x;
        this.y = y;
    }

    public int getX()
    {
        return x;
    }

    public int getY()
    {
        return y;
    }

    public Position plus(Position offset)
    {
        return new Position(x + offset.x, y + offset.y);
    }

    public Position plusAssign(Position offset)
    {
        x += offset.x;
        y += offset.y;
        return this;
    }

    @Override
    public boolean equals(Object obj)
    {
        if (this == obj)
            return true;
        if (!(obj instanceof Position))
            return false;
        Position other = (Position) obj;
        return x == other.x && y == other.y;
    }

    @Override
    public int hashCode()
    {
        return Objects.hash(x, y);
    }

    @Override
    public int compareTo(Position other)
    {
        if (y != other.y)
            return Integer.compare(y, other.y);
        return Integer.compare(x, other.x);
    }

    @Override
    public String toString()
    {
        return "(" + x + ", " + y + ")";
    }
}