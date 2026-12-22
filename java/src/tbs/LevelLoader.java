package tbs;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;

public final class LevelLoader
{
    private LevelLoader()
    {
    }

    public static Level load(String path)
    {
        List<String> lines;
        try
        {
            lines = Files.readAllLines(Path.of(path));
        }
        catch (IOException error)
        {
            throw new InvalidLevelFileException("не удалось открыть файл: " + path);
        }

        Integer fieldSize = null;
        Integer difficulty = null;
        List<UnitSpawn> spawns = new ArrayList<>();

        int lineNumber = 0;
        for (String rawLine : lines)
        {
            ++lineNumber;

            int comment = rawLine.indexOf('#');
            if (comment >= 0)
                rawLine = rawLine.substring(0, comment);

            String line = rawLine.trim();
            if (line.isEmpty())
                continue;

            String[] tokens = line.split("\\s+");
            String command = tokens[0];

            if (command.equals("size"))
            {
                if (tokens.length < 2)
                    throw new InvalidLevelFileException("строка " + lineNumber
                            + ": ожидается size <число>");
                int value = parseInt(tokens[1], lineNumber, "ожидается size <число>");
                if (fieldSize != null)
                    throw new InvalidLevelFileException("строка " + lineNumber
                            + ": размер поля уже задан");
                fieldSize = value;
            }
            else if (command.equals("difficulty"))
            {
                if (tokens.length < 2)
                    throw new InvalidLevelFileException("строка " + lineNumber
                            + ": ожидается difficulty <число>");
                int value = parseInt(tokens[1], lineNumber, "ожидается difficulty <число>");
                if (difficulty != null)
                    throw new InvalidLevelFileException("строка " + lineNumber
                            + ": сложность уже задана");
                difficulty = value;
            }
            else if (command.equals("spawn"))
            {
                if (tokens.length < 5)
                    throw new InvalidLevelFileException("строка " + lineNumber
                            + ": ожидается spawn <сторона> <тип> <x> <y>");

                Side side = parseSide(tokens[1], lineNumber);
                UnitKind kind = parseKind(tokens[2], lineNumber);
                int x = parseInt(tokens[3], lineNumber,
                        "ожидается spawn <сторона> <тип> <x> <y>");
                int y = parseInt(tokens[4], lineNumber,
                        "ожидается spawn <сторона> <тип> <x> <y>");
                spawns.add(new UnitSpawn(side, kind, x, y));
            }
            else
            {
                throw new InvalidLevelFileException("строка " + lineNumber
                        + ": неизвестная команда «" + command + "»");
            }
        }

        if (fieldSize == null)
            throw new InvalidLevelFileException("не задан размер поля (size)");
        if (difficulty == null)
            throw new InvalidLevelFileException("не задана сложность (difficulty)");

        return new Level(fieldSize, difficulty, spawns);
    }

    private static int parseInt(String value, int lineNumber, String expected)
    {
        try
        {
            return Integer.parseInt(value);
        }
        catch (NumberFormatException error)
        {
            throw new InvalidLevelFileException("строка " + lineNumber
                    + ": " + expected);
        }
    }

    private static Side parseSide(String value, int lineNumber)
    {
        if (value.equals("player"))
            return Side.PLAYER;
        if (value.equals("enemy"))
            return Side.ENEMY;

        throw new InvalidLevelFileException("строка " + lineNumber
                + ": неизвестная сторона «" + value + "»");
    }

    private static UnitKind parseKind(String value, int lineNumber)
    {
        if (value.equals("warrior"))
            return UnitKind.WARRIOR;
        if (value.equals("archer"))
            return UnitKind.ARCHER;
        if (value.equals("mage"))
            return UnitKind.MAGE;
        if (value.equals("tower"))
            return UnitKind.TOWER;

        throw new InvalidLevelFileException("строка " + lineNumber
                + ": неизвестный тип юнита «" + value + "»");
    }
}
