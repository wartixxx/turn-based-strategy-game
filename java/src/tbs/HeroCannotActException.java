package tbs;

public class HeroCannotActException extends GameException
{
    public HeroCannotActException(String reason)
    {
        super("герой не может действовать: " + reason);
    }
}