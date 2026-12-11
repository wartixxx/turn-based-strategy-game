package tbs;

import java.util.ArrayList;
import java.util.List;

public class Main
{
    public static void main(String[] args)
    {
        Field field = new Field(10);
        System.out.println("Поле " + field.getSize() + "x" + field.getSize() + " создано");

        System.out.println("\n1. Список BaseUnit");
        List<BaseUnit> units = new ArrayList<>();
        units.add(new Warrior(1, 1, field, Side.PLAYER));
        units.add(new Archer(2, 1, field, Side.PLAYER));
        units.add(new Mage(3, 1, field, Side.PLAYER));
        units.add(new Tower(8, 8, field, Side.ENEMY));

        for (BaseUnit unit : units)
            System.out.println(unit.describe());

        System.out.println("\n2. Работа через базовый интерфейс");
        System.out.println("Warrior и Tower — враги: " + units.get(0).isEnemy(units.get(3)));
        units.get(0).takeDamage(50);
        System.out.println(units.get(0).describe());
        System.out.println("Жив после урона: " + units.get(0).isAlive());

        System.out.println("\n3. protected: движение и лечение только у героев");
        Warrior warrior = new Warrior(4, 4, field, Side.PLAYER);
        System.out.println("MoveTo(5, 5): " + warrior.moveTo(5, 5));
        warrior.takeDamage(100);
        warrior.heal(30);
        System.out.println(warrior.describe());

        System.out.println("\n4. Глубокое и поверхностное копирование");
        Mage first = new Mage(3, 3, field, Side.PLAYER);

        Mage shallow = first.shallowCopy();
        shallow.getSpell().setPower(60);
        System.out.println("Поверхностная копия: first = " + first.getSpell().getPower()
                + ", shallow = " + shallow.getSpell().getPower());

        Mage deep = first.copy();
        deep.getSpell().setPower(100);
        System.out.println("Глубокая копия:      first = " + first.getSpell().getPower()
                + ", deep = " + deep.getSpell().getPower());

        System.out.println("\n5. this, equals и hashCode");
        Warrior clone = warrior.copy();
        System.out.println("warrior.equals(warrior): " + warrior.equals(warrior));
        System.out.println("warrior.equals(clone):   " + warrior.equals(clone));
        System.out.println("warrior == clone:        " + (warrior == clone));

        System.out.println("\n6. Лечение только героев");
        Mage healer = new Mage(5, 5, field, Side.PLAYER);
        healer.castHeal(warrior);

        System.out.println("\n7. Отряд");
        Squad squad = new Squad(Side.PLAYER, field);
        squad.createWarrior(6, 6);
        squad.createArcher(7, 7);
        squad.createMage(8, 8);
        System.out.println("Юнитов в отряде: " + squad.getUnits().size());
        System.out.println("Есть живые: " + squad.hasAliveUnits());

        System.out.println("\n8. Статический счётчик");
        System.out.println("Создано объектов BaseUnit: " + BaseUnit.getCreatedCount());
    }
}