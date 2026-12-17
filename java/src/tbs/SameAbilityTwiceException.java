package tbs;

public class SameAbilityTwiceException extends GameException
{
    public SameAbilityTwiceException(String name)
    {
        super("нельзя применять «" + name + "» дважды подряд");
    }
}