package tbs;

public class InvalidTargetException extends GameException
{
    public InvalidTargetException(String reason)
    {
        super("недопустимая цель: " + reason);
    }
}