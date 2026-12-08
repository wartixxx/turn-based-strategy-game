package tbs;

public class GameLog implements AutoCloseable
{
    private final String name;
    private boolean closed = false;

    public GameLog(String name)
    {
        if (name == null)
            throw new IllegalArgumentException("name must not be null");
        this.name = name;
        System.out.println("Журнал \"" + name + "\" открыт");
    }

    public void write(String line)
    {
        if (closed)
            throw new IllegalArgumentException("Журнал \"" + name + "\" открыт");
        System.out.println(" [лог] " + line);
    }

    @Override
    public void close()
    {
        closed = true;
        System.out.println("Журнал \"" + name + "\" закрыт");
    }
}