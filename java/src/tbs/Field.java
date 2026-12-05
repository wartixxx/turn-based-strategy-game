package tbs;

public class Field
{
    private final int size;

    public Field(int size)
    {
        if (size <= 0)
            throw new IllegalArgumentException("size must be positive");
        this.size = size;
    }

    public int getSize()
    {
        return size;
    }

    public boolean isInside(int x, int y)
    {
        return x >= 0 && x < size && y >= 0 && y < size;
    }

    public double distance(int x1, int y1, int x2, int y2)
    {
        int dx = x2 - x1;
        int dy = y2 - y1;
        return Math.sqrt(dx * dx + dy * dy);
    }

    @Override
    public String toString()
    {
        return "Field(" + size + "x" + size + ")";
    }
    
}