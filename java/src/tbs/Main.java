package tbs;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;
import java.util.function.Function;
import java.util.function.Predicate;
import java.util.stream.Collectors;

public class Main
{
    sealed interface BattleEvent permits AttackEvent, MoveEvent, CastEvent {}

    record AttackEvent(int attackerId, int targetId, int damage) implements BattleEvent {}

    record MoveEvent(int unitId, Position to) implements BattleEvent {}

    record CastEvent(int casterId, String ability, int targetId) implements BattleEvent {}

    static final class DamageCalculator
    {
        private Function<BaseUnit, Integer> rule;

        DamageCalculator(Function<BaseUnit, Integer> rule)
        {
            this.rule = rule;
        }

        int calculate(BaseUnit attacker)
        {
            return rule.apply(attacker);
        }

        void setRule(Function<BaseUnit, Integer> rule)
        {
            this.rule = rule;
        }
    }

    private static <T> void printAll(Iterable<T> items)
    {
        items.forEach(item -> System.out.print(item + "; "));
        System.out.println();
    }

    public static void main(String[] args)
    {
        Field field = new Field(10);
        Squad players = new Squad(Side.PLAYER, field);
        Squad enemies = new Squad(Side.ENEMY, field);

        Warrior warrior = players.createWarrior(1, 1);
        Archer archer = players.createArcher(2, 1);
        Mage mage = players.createMage(1, 3);
        Tower tower = enemies.createTower(9, 9);

        warrior.takeDamage(60);
        archer.takeDamage(30);

        System.out.println("\n1. Отряд игрока");
        players.getUnits().forEach(unit -> System.out.println("  " + unit));

        Side[] sides = Side.values();
        System.out.println("  стороны: " + Arrays.stream(sides)
                .map(Side::getDisplayName)
                .collect(Collectors.joining(", ")));

        System.out.println("\n2. Очередь ходов");
        LinkedList<Integer> turnQueue = new LinkedList<>(
                List.of(warrior.getId(), archer.getId(), mage.getId(), tower.getId()));
        System.out.print("  очередь: ");
        printAll(turnQueue);

        List<Integer> turnSnapshot = new ArrayList<>(turnQueue);
        System.out.print("  снимок очереди: ");
        printAll(turnSnapshot);

        int mageTurn = turnQueue.indexOf(mage.getId());
        turnQueue.add(mageTurn, 999);
        System.out.print("  подкрепление #999 перед магом: ");
        printAll(turnQueue);

        turnQueue.remove(Integer.valueOf(tower.getId()));
        System.out.print("  после выбывания башни: ");
        printAll(turnQueue);

        List<BaseUnit> units = players.getUnits();
        System.out.println("  суммарное здоровье отряда: " + Squad.totalHealth(units));
        System.out.println("  здоровье первых двух юнитов: "
                + Squad.totalHealth(units.subList(0, 2)));

        System.out.println("\n3. Бой");

        DamageCalculator calculator = new DamageCalculator(attacker -> attacker.getAttackDamage());
        int normalDamage = calculator.calculate(warrior);

        calculator.setRule(attacker -> attacker.getAttackDamage() / 2);
        int weakDamage = calculator.calculate(warrior);

        calculator.setRule(attacker -> Math.max(1, attacker.getAttackDamage() - 10));
        int armoredDamage = calculator.calculate(warrior);

        System.out.println("  урон: обычный " + normalDamage
                + ", при бессилии " + weakDamage
                + ", с защитой 10 " + armoredDamage);

        HealAbility healAbility = new HealAbility();
        FreezeAbility freezeAbility = new FreezeAbility();

        List<BattleEvent> events = new ArrayList<>(List.of(
                new AttackEvent(warrior.getId(), tower.getId(), normalDamage),
                new MoveEvent(archer.getId(), new Position(3, 1)),
                new CastEvent(mage.getId(), healAbility.getName(), warrior.getId()),
                new CastEvent(mage.getId(), freezeAbility.getName(), tower.getId()),
                new AttackEvent(warrior.getId(), tower.getId(), normalDamage)));

        TreeMap<String, Integer> abilityUses = new TreeMap<>();
        events.forEach(event ->
        {
            switch (event)
            {
                case AttackEvent attack -> System.out.println("  атака: #" + attack.attackerId()
                        + " → #" + attack.targetId() + ", урон " + attack.damage());
                case MoveEvent move -> System.out.println("  перемещение: #" + move.unitId()
                        + " → " + move.to());
                case CastEvent cast ->
                {
                    System.out.println("  способность: " + cast.ability()
                            + " (маг #" + cast.casterId() + " → #" + cast.targetId() + ")");
                    abilityUses.merge(cast.ability(), 1, Integer::sum);
                }
            }
        });

        System.out.println("  применения способностей:");
        abilityUses.forEach((name, count) -> System.out.println("    " + name + ": " + count));

        int totalDamage = events.stream()
                .mapToInt(event -> switch (event)
                {
                    case AttackEvent attack -> attack.damage();
                    case MoveEvent move -> 0;
                    case CastEvent cast -> 0;
                })
                .sum();
        System.out.println("  суммарный урон: " + totalDamage);

        System.out.println("\n4. Лечение");

        BaseUnit weakest = players.findWeakest();
        if (weakest != null)
            System.out.println("  меньше всего HP у союзника: " + weakest);

        BaseUnit strongest = enemies.findStrongest();
        if (strongest != null)
            System.out.println("  больше всего HP у врага: " + strongest);

        BaseUnit byId = players.find(warrior.getId());
        if (byId != null)
            System.out.println("  поиск по id " + warrior.getId() + ": " + byId);

        BaseUnit byPos = players.find(new Position(2, 1));
        if (byPos != null)
            System.out.println("  поиск по позиции (2, 1): " + byPos);
        
        List<Integer> healths = players.getHealths();
        System.out.print("  здоровье отряда: ");
        printAll(healths);

        List<BaseUnit> wounded = players.getUnits().stream()
                .filter(unit -> unit.isAlive() && unit.getHealth() < unit.getMaxHealth())
                .collect(Collectors.toCollection(ArrayList::new));

        wounded.sort(Comparator.comparingInt(BaseUnit::getHealth));

        System.out.print("  кого лечить первым: ");
        wounded.forEach(unit -> System.out.print("#" + unit.getId()
                + "(" + unit.getHealth() + ") "));
        System.out.println();

        List<Integer> aliveIds = players.getUnits().stream()
                .filter(BaseUnit::isAlive)
                .map(BaseUnit::getId)
                .toList();
        System.out.print("  живые: ");
        aliveIds.forEach(id -> System.out.print("#" + id + "; "));
        System.out.println();

        System.out.println("  враги ещё живы: " + enemies.hasAliveUnits());

        System.out.println("\n5. Захват переменных");

        int healThreshold = 120;
        Predicate<BaseUnit> byValue = unit ->
                unit.isAlive() && unit.getHealth() < healThreshold;
        // healThreshold = 160; // не скомпилируется: переменная должна быть effectively final
        int changedThreshold = 160;
        Predicate<BaseUnit> byChangedThreshold = unit ->
                unit.isAlive() && unit.getHealth() < changedThreshold;

        System.out.println("  порог 120 (захват effectively final): "
                + players.getUnits().stream().filter(byValue).count());
        System.out.println("  порог 160 (другая effectively final переменная): "
                + players.getUnits().stream().filter(byChangedThreshold).count());

        warrior.addEffect(EffectType.POISON, 1, 15);
        warrior.beginTurn();
        warrior.endTurn();
        System.out.println("  отравление после конца хода: "
                + warrior.hasEffect(EffectType.POISON));

        System.out.println("\n6. Обобщённая лямбда");
        System.out.print("  ArrayList<Integer>: ");
        printAll(healths);
        System.out.print("  LinkedList<Integer>: ");
        printAll(turnQueue);
    }
}