package tbs;

public class InvalidLevelFileException extends GameException
{
    public InvalidLevelFileException(String reason)
    {
        super("некорректный файл уровня: " + reason);
    }
}
