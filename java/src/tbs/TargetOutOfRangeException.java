package tbs;

public class TargetOutOfRangeException extends GameException
{
    public TargetOutOfRangeException(double distance, double range)
    {
        super("цель вне дальности: " + distance + " > " + range);
    }
}