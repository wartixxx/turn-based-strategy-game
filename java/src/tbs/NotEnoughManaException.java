package tbs;

public class NotEnoughManaException extends GameException
{
    public NotEnoughManaException(int current, int cost)
    {
        super("недостаточно маны: " + current + " < " + cost);
    }
}