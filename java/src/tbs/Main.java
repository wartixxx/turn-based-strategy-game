package tbs;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main
{
    private static void printAbility(Ability ability)
    {
        System.out.println("  " + ability.getName()
                + ": мана " + ability.getManaCost()
                + ", дальность " + ability.getRange()
                + ", цель — " + (ability.targetsAllies() ? "союзник" : "враг"));
    }

    private static void applyAbility(Ability ability, EffectTarget target)
    {
        System.out.println("  применяем «" + ability.getName() + "»");
        ability.apply(target);
    }

    public static void main(String[] args)
    {
        Field field = new Field(10);
        System.out.println("Поле " + field.getSize() + "x" + field.getSize() + " создано");

        System.out.println("\n1. Интерфейс Ability и его реализации");
        Ability healAbility = new HealAbility();
        Ability freezeAbility = new FreezeAbility();
        printAbility(healAbility);
        printAbility(freezeAbility);

        System.out.println("\n2. Код, работающий через интерфейсы");
        Warrior warrior = new Warrior(1, 1, field, Side.PLAYER);
        Mage mage = new Mage(2, 1, field, Side.PLAYER);
        Archer archer = new Archer(1, 3, field, Side.PLAYER);
        Warrior enemy = new Warrior(2, 2, field, Side.ENEMY);
        Warrior enemy2 = new Warrior(3, 2, field, Side.ENEMY);
        Tower tower = new Tower(8, 8, field, Side.ENEMY);

        warrior.takeDamage(100);
        enemy.takeDamage(20);

        applyAbility(healAbility, warrior);
        System.out.println("  Warrior после лечения: HP " + warrior.getHealth());

        applyAbility(freezeAbility, enemy);
        System.out.println("  враг после обморожения: HP " + enemy.getHealth());

        System.out.println("\n3. Множественное наследование: BaseHero extends BaseUnit implements EffectTarget");
        EffectTarget asTarget = warrior;
        asTarget.healFromSpell(10);
        System.out.println("  Warrior через EffectTarget: HP " + warrior.getHealth());

        System.out.println("\n4. Раннее и позднее связывание");
        List<BaseUnit> units = new ArrayList<>();
        units.add(warrior);
        units.add(archer);
        units.add(mage);
        units.add(tower);
        BaseUnit unitPtr = mage;

        System.out.println("  BaseUnit: getKind()  = " + unitPtr.getKind()
                + "  (раннее, по типу ссылки)");
        System.out.println("  BaseUnit: describe() = " + unitPtr.describe()
                + "  (позднее, по типу объекта)");
        System.out.println("  Mage напрямую: getKind() = " + mage.getKind());

        for (BaseUnit unit : units)
            System.out.println("  #" + unit.getId()
                    + " getKind(): " + unit.getKind()
                    + " | describe(): " + unit.describe());

        System.out.println("\n5. instanceof: кому можно применять способность");
        for (BaseUnit unit : units)
        {
            if (unit instanceof EffectTarget)
                System.out.println("  #" + unit.getId() + ": цель способности доступна");
            else
                System.out.println("  #" + unit.getId() + ": не цель способности");
        }

        System.out.println("\n6. Конфигурирование объекта поведения");
        System.out.println("  по умолчанию: " + mage.describe());

        archer.takeDamage(80);
        archer.addEffect(EffectType.WEAKNESS, 2, 0);
        System.out.println("  Archer до лечения: HP " + archer.getHealth()
                + ", бессилие: "
                + (archer.hasEffect(EffectType.WEAKNESS) ? "да" : "нет"));

        mage.castActiveAbility(archer);
        System.out.println("  Archer после лечения: HP " + archer.getHealth()
                + ", бессилие: "
                + (archer.hasEffect(EffectType.WEAKNESS) ? "да" : "нет"));
        System.out.println("  мана мага: " + mage.getMana());

        System.out.println("  динамическая замена способности:");
        mage.selectAbility(new FreezeAbility());
        System.out.println("  теперь: " + mage.describe());

        mage.castActiveAbility(enemy);
        System.out.println("  враг #" + enemy.getId() + ": HP " + enemy.getHealth()
                + ", оковы: "
                + (enemy.hasEffect(EffectType.ROOTS) ? "да" : "нет"));

        enemy.beginTurn();
        System.out.println("  шаг в оковах: "
                + (enemy.moveTo(3, 3) ? "удалось" : "запрещено"));
        enemy.endTurn();
        System.out.println("  после endTurn оковы: "
                + (enemy.hasEffect(EffectType.ROOTS) ? "да" : "нет"));
        System.out.println("  шаг после снятия оков: "
                + (enemy.moveTo(3, 3) ? "удалось" : "запрещено"));

        System.out.println("\n7. Исключения");
        mage.restoreMana();
        System.out.println("  мана после restoreMana: " + mage.getMana());

        try
        {
            mage.castActiveAbility(enemy2);       // «Обморожение» подряд
        }
        catch (SameAbilityTwiceException e)
        {
            System.out.println("  SameAbilityTwiceException: " + e.getMessage());
        }
        catch (GameException e)
        {
            System.out.println("  GameException: " + e.getMessage());
        }
        finally
        {
            System.out.println("  [finally] попытка 1 завершена");
        }

        mage.selectAbility(new HealAbility());
        mage.restoreMana();
        try
        {
            mage.castActiveAbility(archer);       // маны мало
        }
        catch (NotEnoughManaException e)
        {
            System.out.println("  NotEnoughManaException: " + e.getMessage());
        }
        finally
        {
            System.out.println("  [finally] попытка 2 завершена");
        }

        mage.restoreMana();
        mage.restoreMana();
        archer.takeDamage(50);
        try
        {
            mage.castActiveAbility(archer);       // успешное лечение
        }
        catch (GameException e)
        {
            System.out.println("  GameException: " + e.getMessage());
        }
        finally
        {
            System.out.println("  [finally] успешная попытка завершена");
        }
        System.out.println("  после успешного лечения: мана " + mage.getMana()
                + ", HP лучника " + archer.getHealth());

        Warrior farEnemy = new Warrior(9, 9, field, Side.ENEMY);
        mage.selectAbility(new FreezeAbility());
        try
        {
            mage.castActiveAbility(farEnemy);     // слишком далеко
        }
        catch (TargetOutOfRangeException e)
        {
            System.out.println("  TargetOutOfRangeException: " + e.getMessage());
        }
        catch (GameException e)
        {
            System.out.println("  GameException: " + e.getMessage());
        }

        try
        {
            mage.castActiveAbility(tower);        // башня — не герой
        }
        catch (InvalidTargetException e)
        {
            System.out.println("  InvalidTargetException: " + e.getMessage());
        }
        catch (GameException e)
        {
            System.out.println("  GameException: " + e.getMessage());
        }
        catch (RuntimeException e)
        {
            System.out.println("  RuntimeException: " + e.getMessage());
        }

        mage.selectAbility(new HealAbility());
        try
        {
            mage.castActiveAbility(enemy);        // лечить врага нельзя
        }
        catch (InvalidTargetException e)
        {
            System.out.println("  InvalidTargetException: " + e.getMessage());
        }
        catch (GameException e)
        {
            System.out.println("  GameException: " + e.getMessage());
        }

        mage.selectAbility(new FreezeAbility());
        enemy2.takeDamage(1000);
        try
        {
            mage.castActiveAbility(enemy2);       // цель мертва
        }
        catch (InvalidTargetException e)
        {
            System.out.println("  InvalidTargetException: " + e.getMessage());
        }

        mage.addEffect(EffectType.STUN, 1, 0);
        try
        {
            mage.castActiveAbility(archer);       // маг оглушён
        }
        catch (HeroCannotActException e)
        {
            System.out.println("  HeroCannotActException: " + e.getMessage());
        }
        mage.endTurn();

        System.out.println("\n8. Comparable: сортировка юнитов");
        List<BaseUnit> unsorted = new ArrayList<>();
        unsorted.add(tower);
        unsorted.add(mage);
        unsorted.add(warrior);
        unsorted.add(archer);

        System.out.print("  до сортировки: ");
        for (BaseUnit unit : unsorted)
            System.out.print("#" + unit.getId() + " ");
        System.out.println();

        Collections.sort(unsorted);

        System.out.print("  после сортировки: ");
        for (BaseUnit unit : unsorted)
            System.out.print("#" + unit.getId() + " ");
        System.out.println();

        System.out.println("\nКонец main");
    }
}