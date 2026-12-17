package tbs;

public enum EffectType
{
    POISON("отравление"),
    STUN("оглушение"),
    WEAKNESS("бессилие"),
    ROOTS("оковы");

    private final String displayName;

    EffectType(String displayName)
    {
        this.displayName = displayName;
    }

    public String getDisplayName()
    {
        return displayName;
    }
}