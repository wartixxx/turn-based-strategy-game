package tbs;

import java.util.List;

public class ConsoleView
{
    private static final String RESET = "\033[0m";
    private static final String PLAYER = "\033[36m";
    private static final String ENEMY = "\033[31m";
    private static final String CURRENT = "\033[1;33m";
    private static final String DIM = "\033[90m";

    private final int levelNumber;
    private final boolean useColor;

    public ConsoleView(int levelNumber)
    {
        this(levelNumber, true);
    }

    public ConsoleView(int levelNumber, boolean useColor)
    {
        this.levelNumber = levelNumber;
        this.useColor = useColor;
    }

    private static String padRight(String text, int width)
    {
        if (text.length() >= width)
            return text;
        return text + " ".repeat(width - text.length());
    }

    private String colored(String color, String text)
    {
        if (!useColor)
            return text;
        return color + text + RESET;
    }

    private static String unitTypeName(BaseUnit unit)
    {
        if (unit instanceof Warrior)
            return "Воин";
        if (unit instanceof Archer)
            return "Лучник";
        if (unit instanceof Mage)
            return "Маг";
        if (unit instanceof Tower)
            return "Башня";
        return "Юнит";
    }

    private static char unitSymbol(BaseUnit unit)
    {
        char symbol = '?';
        if (unit instanceof Warrior)
            symbol = 'W';
        else if (unit instanceof Archer)
            symbol = 'A';
        else if (unit instanceof Mage)
            symbol = 'M';
        else if (unit instanceof Tower)
            symbol = 'T';

        if (unit.getSide() == Side.ENEMY)
            symbol = Character.toLowerCase(symbol);
        return symbol;
    }

    private static String unitCell(BaseUnit unit)
    {
        return "" + unitSymbol(unit) + unit.getId();
    }

    private static String healthText(BaseUnit unit)
    {
        return unit.getHealth() + "/" + unit.getMaxHealth();
    }

    private static String manaText(BaseUnit unit)
    {
        if (!(unit instanceof Mage mage))
            return "—";
        return mage.getMana() + "/" + mage.getMaxMana();
    }

    private static String abilityText(BaseUnit unit)
    {
        if (!(unit instanceof Mage mage) || mage.getAbility() == null)
            return "—";

        String name = mage.getAbilityName();
        if (name.equals("Электрический заряд"))
            return "Эл. заряд";
        return name;
    }

    private static String positionText(BaseUnit unit)
    {
        return "(" + unit.getPosX() + "," + unit.getPosY() + ")";
    }

    private static String effectsText(BaseUnit unit)
    {
        if (!(unit instanceof BaseHero hero))
            return "—";

        List<ActiveEffect> effects = hero.getEffects();
        if (effects.isEmpty())
            return "—";

        StringBuilder result = new StringBuilder();
        for (ActiveEffect effect : effects)
        {
            if (result.length() > 0)
                result.append(", ");
            result.append(effect.getType().getDisplayName())
                    .append(' ')
                    .append(effect.getTurnsLeft());
            if (effect.getType() == EffectType.POISON)
                result.append('×').append(effect.getPower());
        }
        return result.toString();
    }

    private void drawSquad(StringBuilder out, String title, Squad squad, BaseUnit current)
    {
        out.append("\n=== ").append(title).append(" ===\n");
        out.append(padRight("#", 3))
                .append(padRight("Тип", 9))
                .append(padRight("HP", 9))
                .append(padRight("Мана", 9))
                .append(padRight("Способность", 14))
                .append(padRight("Поз.", 7))
                .append("Эффекты\n");

        for (BaseUnit unit : squad.getUnits())
        {
            boolean isCurrent = current != null && unit.getId() == current.getId();
            String id = (isCurrent ? ">" : " ") + unit.getId();

            out.append(padRight(id, 3))
                    .append(padRight(unitTypeName(unit), 9))
                    .append(padRight(healthText(unit), 9))
                    .append(padRight(manaText(unit), 9))
                    .append(padRight(abilityText(unit), 14))
                    .append(padRight(positionText(unit), 7))
                    .append(effectsText(unit));

            if (!unit.isAlive())
                out.append("  (мёртв)");

            out.append('\n');
        }
    }

    public void draw(Battle battle, List<LogLine> log)
    {
        StringBuilder out = new StringBuilder();
        out.append("\033[2J\033[H");

        if (battle.getLevel() != null)
            out.append("=== Уровень ").append(levelNumber).append(" ===\n");
        else
            out.append("=== Бой ===\n");

        out.append("Очередь: ").append(battle.getQueue().getUpcomingTurns(6)).append('\n');

        BaseUnit current = battle.getCurrentUnit();
        if (current != null)
        {
            out.append("Ход: ").append(current.describe());
            if (current instanceof BaseHero hero)
            {
                out.append(" | перемещение ").append(hero.getMovePoints())
                        .append(" | действие ").append(hero.getActionPoints());
            }
            out.append('\n');
        }
        else
        {
            out.append("Ход: автоматический\n");
        }

        out.append('\n');

        Field field = battle.getField();
        int size = field.getSize();
        BaseUnit[][] cells = new BaseUnit[size][size];

        for (BaseUnit unit : battle.getPlayers().getUnits())
        {
            if (unit.isAlive())
                cells[unit.getPosY()][unit.getPosX()] = unit;
        }
        for (BaseUnit unit : battle.getEnemies().getUnits())
        {
            if (unit.isAlive())
                cells[unit.getPosY()][unit.getPosX()] = unit;
        }

        out.append("    ");
        for (int x = 0; x < size; ++x)
            out.append(padRight("x" + x, 4));
        out.append('\n');

        for (int y = 0; y < size; ++y)
        {
            out.append('y').append(String.format("%2d", y)).append(' ');
            for (int x = 0; x < size; ++x)
            {
                BaseUnit unit = cells[y][x];
                String visible;
                String color;

                if (unit == null)
                {
                    visible = "·";
                    color = DIM;
                }
                else
                {
                    visible = unitCell(unit);
                    if (current != null && unit.getId() == current.getId())
                    {
                        visible = ">" + visible;
                        color = CURRENT;
                    }
                    else
                    {
                        color = unit.getSide() == Side.PLAYER ? PLAYER : ENEMY;
                    }
                }

                out.append(colored(color, padRight(visible, 4)));
            }
            out.append('\n');
        }

        drawSquad(out, "Игрок", battle.getPlayers(), current);
        drawSquad(out, "Противник", battle.getEnemies(), current);

        out.append("\nПоследние события:\n");
        if (log.isEmpty())
        {
            out.append("  —\n");
        }
        else
        {
            for (LogLine entry : log)
            {
                if (entry.enemy())
                    out.append("  ").append(colored(ENEMY, entry.text())).append('\n');
                else
                    out.append("  ").append(entry.text()).append('\n');
            }
        }

        out.append("\nКоманды: move x y | attack id | cast id | select ability id | end | quit\n");

        System.out.print(out);
        System.out.flush();
    }
}
