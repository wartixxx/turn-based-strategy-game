package tbs;

import java.util.List;
import java.util.stream.Collectors;

public class Main
{
    private static void printOrder(List<Integer> order)
    {
        System.out.println(order.stream()
                .map(id -> "#" + id)
                .collect(Collectors.joining(" ")));
    }

    public static void main(String[] args)
    {
        Field field = new Field(10);
        Squad players = new Squad(Side.PLAYER, field);
        Squad enemies = new Squad(Side.ENEMY, field);

        players.createWarrior(1, 1);
        Archer archer = players.createArcher(2, 1);
        players.createMage(1, 3);
        Tower tower = enemies.createTower(9, 9);

        TurnQueue queue = new TurnQueue();
        queue.build(players, enemies, 42);

        System.out.print("Порядок по зерну 42: ");
        printOrder(queue.getOrder());

        System.out.println("Ближайшие 5 ходов: " + queue.getUpcomingTurns());

        BaseUnit current = queue.next();
        if (current != null)
        {
            System.out.println("Сейчас ходит: " + current.describe());
            System.out.println("Ближайшие 5 ходов: " + queue.getUpcomingTurns());
        }

        for (int i = 0; i < 4; ++i)
        {
            BaseUnit unit = queue.next();
            System.out.println("Ходит: " + (unit != null ? unit.describe() : "нет живых"));
        }

        archer.takeDamage(archer.getHealth());
        System.out.println("Лучник погиб, ближайшие ходы: " + queue.getUpcomingTurns());

        queue.skipDead();
        System.out.print("После SkipDead порядок: ");
        printOrder(queue.getOrder());

        tower.takeDamage(tower.getHealth());
        queue.remove(tower);
        System.out.print("После Remove башни порядок: ");
        printOrder(queue.getOrder());

        System.out.println("Оставшиеся ходы: " + queue.getUpcomingTurns());
    }
}
