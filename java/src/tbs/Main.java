package tbs;

import java.lang.ref.WeakReference;

public class Main
{
   public static void main(String[] args)
   {
    System.out.println("    1. Композиция и агрегация    ");

    //Агрегация: поле создается отдельно и передается отряду ссылкой
    Field field = new Field(10);
    System.out.println("Поле " + field.getSize() + "x" + field.getSize() + " создано");
   

    Squad player = new Squad(Side.PLAYER, field);
    Squad enemy = new Squad(Side.ENEMY, field);

    //Композиция: юнитов создает сам отряд через createUnit
    player.createUnit(2, 3, 200, 30, 1.5);
    player.createUnit(3, 4, 150, 20, 4.0);
    enemy.createUnit(7, 7, 120, 15, 2.0);

    System.out.println("Юнитов у игрока: " + player.getUnits().size());
    System.out.println("Юнитов у врага:  " + enemy.getUnits().size());
   
    //Агрегация: отряд можно "забыть", а поле остается доступным
    player = null;
    System.out.println("Поcле player = null поле все еще доступно: " + field.getSize() + "x" + field.getSize() + " создано");
   
    System.out.println("    2. Ссылки вместо копирования    ");
   
    Squad first = new Squad(Side.PLAYER, field);
    Squad second = first; //вторая ссылка на один и тот же объект

    Unit a = first.createUnit(1, 1, 100, 10, 1.5);
    second.createUnit(1, 2, 80, 8, 2.0);

    System.out.println("first == second: " + (first == second));
    System.out.println("Юнитов через first: " + first.getUnits().size());
    System.out.println("Юнитов через second: " + second.getUnits().size());

    Unit b = a;
    b.takeDamage(40);
    System.out.println("HP через a: " + a.getHealth());
    System.out.println("HP через b: " + b.getHealth());

    first = null;
    System.out.println("После first = null юнитов у second: " + second.getUnits().size());

    System.out.println("    3. Освобождение ресурса    ");

    try (GameLog log = new GameLog("Уровень"))
    {
        log.write("Бой начался");
        log.write("[PLAYER]Воин убил [ENEMY]мага");
    }
    System.out.println("Код после блока try: ресурс уже закрыт");
   
    System.out.println("    4. Сборщик мусора и WeakReference    ");

    //Сильная ссылка не дает GC удалить объект
    Squad strong = new Squad(Side.PLAYER, field);
    WeakReference<Squad> weakOnStrong = new WeakReference<>(strong);
    System.gc();
    System.out.println("Есть сильная ссылка -> объект жив: " + (weakOnStrong.get() != null));
    System.out.println("strong != null: " + (strong != null));

    //Слабая сслыка не удерживает объект
    Squad temp = new Squad(Side.ENEMY, field);
    WeakReference<Squad> weakOnTemp = new WeakReference<>(temp);
    temp = null;
    System.out.println("Слабая ссылка до GC: " + (weakOnTemp.get() != null));
    System.gc();
    System.out.println("Слабая ссылка после GC: " + (weakOnTemp.get() != null));

    //если объект уже собран - get() вернет null
    if (weakOnTemp.get() == null)
        System.out.println("Временный отряд собран сборщиком мусора");
    }
}