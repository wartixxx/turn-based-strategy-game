package tbs;

public enum Side
{
    PLAYER("игрок"),
    ENEMY("враг");

    private final String displayName;

    Side(String displayName)
    {
        this.displayName = displayName;
    }

    public String getDisplayName()
    {
        return displayName;
    }
}