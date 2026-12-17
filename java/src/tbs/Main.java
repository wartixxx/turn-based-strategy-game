package tbs;

public class Main
{
    public static void main(String[] args)
    {
        Field field = new Field(10);
        Squad players = new Squad(Side.PLAYER, field);
        Squad enemies = new Squad(Side.ENEMY, field);

        BaseUnit warrior = players.createWarrior(1, 1);
        BaseUnit archer = players.createArcher(2, 1);
        BaseUnit mage = players.createMage(1, 3);
        BaseUnit tower = enemies.createTower(9, 9);

        System.out.println("\n1. Перегрузка методов Squad::find");
        BaseUnit byId = players.find(warrior.getId());
        BaseUnit byPos = players.find(new Position(2, 1));

        if (byId != null)
            System.out.println("По id " + warrior.getId() + ": " + byId);
        if (byPos != null)
            System.out.println("По позиции (2, 1): " + byPos);

        System.out.println("Несуществующий id: " + (players.find(9999) == null));

        System.out.println("\n2. Перегрузка операторов Position (методы)");
        Position a = new Position(2, 3);
        Position b = new Position(1, 3);
        Position step = new Position(1, 0);

        System.out.println("a = " + a + ", b = " + b + ", step = " + step);
        System.out.println("a == b: " + a.equals(b));
        System.out.println("a == Position(2, 3): " + a.equals(new Position(2, 3)));
        System.out.println("a < b: " + (a.compareTo(b) < 0));
        System.out.println("a > b: " + (a.compareTo(b) > 0));

        Position sum = a.plus(step);
        System.out.println("a + step = " + sum);

        a.plusAssign(step);
        System.out.println("a после += step: " + a);

        System.out.println("\n3. Вывод объектов иерархии");
        System.out.println(warrior);
        System.out.println(archer);
        System.out.println(mage);
        System.out.println(tower);

        System.out.println("\n4. Шаблонная функция Percent");
        System.out.println("Здоровье воина: "
                + NumericUtils.percent(warrior.getHealth(), warrior.getMaxHealth()) + "%");
        System.out.println("Целые числа: " + NumericUtils.percent(3, 12) + "%");
        System.out.println("Дробные числа: " + NumericUtils.percent(2.5, 10.0) + "%");

        System.out.println("\n5. Шаблонный класс AbilityCatalog");
        AbilityCatalog<BaseAbility> allAbilities = new AbilityCatalog<>();
        AbilityCatalog<HealAbility> healAbilities = new AbilityCatalog<>();
        AbilityCatalog<FreezeAbility> freezeAbilities = new AbilityCatalog<>();

        healAbilities.add(new HealAbility());
        freezeAbilities.add(new FreezeAbility());

        System.out.println("Лечебных способностей: " + healAbilities.size());
        System.out.println("Способность лечения: " + healAbilities.get(0).getName());
        System.out.println("Способность обморожения: " + freezeAbilities.get(0).getName());

        allAbilities.takeAll(healAbilities);
        allAbilities.takeAll(freezeAbilities);

        System.out.println("В общем каталоге: " + allAbilities.size());
        System.out.println("В каталоге лечения после переноса: " + healAbilities.size());
        System.out.println("В каталоге обморожения после переноса: " + freezeAbilities.size());

        for (int i = 0; i < allAbilities.size(); ++i)
            System.out.println("  " + (i + 1) + ". " + allAbilities.get(i).getName());
    }
}