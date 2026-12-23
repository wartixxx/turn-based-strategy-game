package tbs;

import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;

public class Main
{
    private static final int MAX_LOG_LINES = 8;
    private static final int LEVEL_COUNT = 2;
    private static final int SEED = 42;

    private static String captureOutput(Runnable action)
    {
        PrintStream old = System.out;
        ByteArrayOutputStream buffer = new ByteArrayOutputStream();
        PrintStream capture = new PrintStream(buffer, true, StandardCharsets.UTF_8);
        System.setOut(capture);
        try
        {
            action.run();
            capture.flush();
        }
        finally
        {
            System.setOut(old);
            capture.close();
        }
        return buffer.toString(StandardCharsets.UTF_8);
    }

    private static void appendLog(List<LogLine> log, String text, boolean autoTurn)
    {
        boolean lastEnemy = false;

        for (String line : text.split("\\R"))
        {
            if (line.isEmpty())
                continue;

            boolean enemy = false;
            if (autoTurn)
            {
                if (line.contains("(враг)"))
                    enemy = true;
                else if (line.contains("(игрок)"))
                    enemy = false;
                else if (line.startsWith("Победа") || line.startsWith("Поражение"))
                    enemy = false;
                else if (line.length() >= 2 && line.charAt(0) == ' ' && line.charAt(1) == ' ')
                    enemy = lastEnemy;
            }
            lastEnemy = enemy;

            log.add(new LogLine(line, enemy));
        }

        while (log.size() > MAX_LOG_LINES)
            log.remove(0);
    }

    private static void appendLog(List<LogLine> log, String text)
    {
        appendLog(log, text, false);
    }

    private static BaseUnit findUnitAny(Battle battle, int id)
    {
        BaseUnit unit = battle.getPlayers().find(id);
        if (unit != null)
            return unit;
        return battle.getEnemies().find(id);
    }

    private static Integer parseInt(String value)
    {
        try
        {
            return Integer.valueOf(value);
        }
        catch (NumberFormatException error)
        {
            return null;
        }
    }

    private static Integer parseFirstInt(String line)
    {
        String trimmed = line.trim();
        if (trimmed.isEmpty())
            return null;
        return parseInt(trimmed.split("\\s+")[0]);
    }

    private static String readLine(BufferedReader input)
    {
        try
        {
            return input.readLine();
        }
        catch (IOException error)
        {
            return null;
        }
    }

    private static int showLevelMenu(BufferedReader input)
    {
        System.out.print("\033[2J\033[H");
        System.out.println("=== Выбор уровня ===");
        for (int level = 1; level <= LEVEL_COUNT; ++level)
            System.out.println(level + ". Уровень " + level);
        System.out.println("0. Выход");

        while (true)
        {
            System.out.print("> ");
            System.out.flush();
            String line = readLine(input);
            if (line == null)
                return 0;

            Integer choice = parseFirstInt(line);
            if (choice != null && choice >= 0 && choice <= LEVEL_COUNT)
                return choice;

            System.out.println("Введите 0, 1 или 2.");
        }
    }

    private static int showAfterBattleMenu(BufferedReader input)
    {
        System.out.println("\n1. Сыграть ещё раз");
        System.out.println("2. Выбрать уровень");
        System.out.println("0. Выход");

        while (true)
        {
            System.out.print("> ");
            System.out.flush();
            String line = readLine(input);
            if (line == null)
                return 0;

            Integer choice = parseFirstInt(line);
            if (choice != null && choice >= 0 && choice <= 2)
                return choice;

            System.out.println("Введите 0, 1 или 2.");
        }
    }

    private static String levelPath(int number)
    {
        String direct = "levels/level" + number + ".txt";
        if (Files.exists(Path.of(direct)))
            return direct;

        String fromRoot = "java/levels/level" + number + ".txt";
        if (Files.exists(Path.of(fromRoot)))
            return fromRoot;

        return direct;
    }

    private static void checkVictory(Battle battle, List<LogLine> log)
    {
        String output = captureOutput(() -> battle.checkVictory());
        appendLog(log, output);
    }

    public static void main(String[] args)
    {
        BufferedReader input = new BufferedReader(
                new InputStreamReader(System.in, StandardCharsets.UTF_8));
        int exitCode = 0;

        try
        {
            int selectedLevel = 0;
            boolean chooseLevel = true;

            while (true)
            {
                if (chooseLevel)
                {
                    selectedLevel = showLevelMenu(input);
                    if (selectedLevel == 0)
                        break;
                    chooseLevel = false;
                }

                Level level = LevelLoader.load(levelPath(selectedLevel));
                final Battle battle = new Battle(SEED);
                captureOutput(() -> battle.start(level));

                ConsoleView view = new ConsoleView(selectedLevel);
                final List<LogLine> log = new ArrayList<>();
                boolean running = true;

                while (running && !battle.isFinished())
                {
                    while (!battle.isFinished() && battle.getCurrentUnit() == null)
                    {
                        String output = captureOutput(battle::nextTurn);
                        appendLog(log, output, true);
                    }

                    if (battle.isFinished())
                        break;

                    boolean endTurn = false;

                    while (running && !endTurn && !battle.isFinished())
                    {
                        view.draw(battle, log);

                        BaseUnit current = battle.getCurrentUnit();
                        if (current == null)
                            break;

                        System.out.print("> ");
                        System.out.flush();

                        String commandLine = readLine(input);
                        if (commandLine == null)
                        {
                            running = false;
                            break;
                        }

                        String trimmed = commandLine.trim();
                        if (trimmed.isEmpty())
                            continue;

                        String[] parts = trimmed.split("\\s+");
                        String action = parts[0];

                        if (action.equals("quit") || action.equals("exit"))
                        {
                            running = false;
                            break;
                        }

                        if (action.equals("end"))
                        {
                            String output = captureOutput(battle::nextTurn);
                            appendLog(log, output, true);
                            endTurn = true;
                            continue;
                        }

                        if (!(current instanceof BaseHero hero))
                        {
                            appendLog(log, "Сейчас ходит не герой");
                            continue;
                        }

                        if (action.equals("select"))
                        {
                            if (parts.length < 3 || !parts[1].equals("ability"))
                            {
                                appendLog(log, "Формат: select ability id");
                                continue;
                            }

                            Integer id = parseInt(parts[2]);
                            if (id == null)
                            {
                                appendLog(log, "Формат: select ability id");
                                continue;
                            }

                            BaseUnit target = battle.getPlayers().find(id);
                            if (!(target instanceof Mage selectedMage))
                            {
                                appendLog(log, "Маг игрока #" + id + " не найден");
                                continue;
                            }
                            if (!selectedMage.isAlive())
                            {
                                appendLog(log, "Маг #" + id + " мёртв");
                                continue;
                            }

                            List<Ability> abilities = Mage.getAvailableAbilities();
                            System.out.println("\nСпособности для " + selectedMage.describe() + ":");
                            for (int i = 0; i < abilities.size(); ++i)
                            {
                                Ability ability = abilities.get(i);
                                System.out.println("  " + (i + 1) + ". " + ability.getName()
                                        + " | мана " + ability.getManaCost()
                                        + " | дальность " + ability.getRange()
                                        + " | " + (ability.targetsAllies() ? "союзник" : "враг"));
                            }
                            System.out.print("Введите номер способности: ");
                            System.out.flush();

                            String choiceLine = readLine(input);
                            if (choiceLine == null)
                            {
                                running = false;
                                break;
                            }

                            Integer choice = parseFirstInt(choiceLine);
                            if (choice == null || choice < 1 || choice > abilities.size())
                            {
                                appendLog(log, "Неверный номер способности");
                                continue;
                            }

                            Ability ability = abilities.get(choice - 1);
                            String output = captureOutput(() -> selectedMage.selectAbility(ability));
                            appendLog(log, output);
                            continue;
                        }

                        if (action.equals("move"))
                        {
                            if (parts.length < 3)
                            {
                                appendLog(log, "Формат: move x y");
                                continue;
                            }

                            Integer x = parseInt(parts[1]);
                            Integer y = parseInt(parts[2]);
                            if (x == null || y == null)
                            {
                                appendLog(log, "Формат: move x y");
                                continue;
                            }

                            boolean[] moved = { false };
                            String output = captureOutput(() ->
                            {
                                moved[0] = hero.moveTo(x, y);
                            });
                            appendLog(log, output);

                            if (moved[0])
                            {
                                appendLog(log, "#" + hero.getId()
                                        + " переместился в (" + x + "," + y + ")");
                                checkVictory(battle, log);
                            }
                            else if (output.isEmpty())
                            {
                                appendLog(log, "Перемещение не выполнено");
                            }
                            continue;
                        }

                        if (action.equals("attack"))
                        {
                            if (parts.length < 2)
                            {
                                appendLog(log, "Формат: attack id");
                                continue;
                            }

                            Integer id = parseInt(parts[1]);
                            if (id == null)
                            {
                                appendLog(log, "Формат: attack id");
                                continue;
                            }

                            BaseUnit target = battle.getEnemies().find(id);
                            if (target == null)
                            {
                                appendLog(log, "Вражеский юнит #" + id + " не найден");
                                continue;
                            }

                            try
                            {
                                String output = captureOutput(() -> hero.attack(target));
                                appendLog(log, output);
                                checkVictory(battle, log);
                            }
                            catch (GameException error)
                            {
                                appendLog(log, error.getMessage());
                            }
                            continue;
                        }

                        if (action.equals("cast"))
                        {
                            if (parts.length < 2)
                            {
                                appendLog(log, "Формат: cast id");
                                continue;
                            }

                            Integer id = parseInt(parts[1]);
                            if (id == null)
                            {
                                appendLog(log, "Формат: cast id");
                                continue;
                            }

                            if (!(hero instanceof Mage caster))
                            {
                                appendLog(log, "Текущий герой не маг");
                                continue;
                            }

                            BaseUnit target = findUnitAny(battle, id);
                            if (target == null)
                            {
                                appendLog(log, "Юнит #" + id + " не найден");
                                continue;
                            }

                            try
                            {
                                String output = captureOutput(() -> caster.castActiveAbility(target));
                                appendLog(log, output);
                                checkVictory(battle, log);
                            }
                            catch (GameException error)
                            {
                                appendLog(log, error.getMessage());
                            }
                            continue;
                        }

                        appendLog(log, "Неизвестная команда: " + action);
                    }
                }

                if (!running)
                {
                    chooseLevel = true;
                    continue;
                }

                if (battle.isFinished())
                {
                    view.draw(battle, log);

                    if (battle.getWinner() == Side.PLAYER)
                        System.out.println("\n=== ПОБЕДА ИГРОКА ===");
                    else if (battle.getWinner() == Side.ENEMY)
                        System.out.println("\n=== ПОРАЖЕНИЕ ===");
                    else
                        System.out.println("\n=== БОЙ ЗАВЕРШЁН ===");

                    int choice = showAfterBattleMenu(input);
                    if (choice == 0)
                        break;
                    if (choice == 2)
                        chooseLevel = true;
                }
            }
        }
        catch (Exception error)
        {
            System.out.println("Ошибка: " + error.getMessage());
            exitCode = 1;
        }

        if (exitCode != 0)
            System.exit(exitCode);
    }
}
