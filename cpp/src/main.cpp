#include "archer.hpp"
#include "baseUnit.hpp"
#include "field.hpp"
#include "mage.hpp"
#include "side.hpp"
#include "squad.hpp"
#include "tower.hpp"
#include "turnQueue.hpp"
#include "warrior.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

int main()
{
    const auto field = std::make_shared<tbs::Field>(10);
    tbs::Squad players{ tbs::Side::ePlayer, field };
    tbs::Squad enemies{ tbs::Side::eEnemy, field };

    players.CreateWarrior(1, 1);
    tbs::BaseUnit& archer = players.CreateArcher(2, 1);
    players.CreateMage(1, 3);
    tbs::BaseUnit& tower = enemies.CreateTower(9, 9);

    const auto printOrder = [](const std::vector<int>& order)
    {
        std::ranges::for_each(order, [](int id)
        {
            std::cout << '#' << id << ' ';
        });
        std::cout << '\n';
    };

    tbs::TurnQueue queue;
    queue.Build(players, enemies, 42);

    std::cout << "Порядок по зерну 42: ";
    printOrder(queue.GetOrder());

    std::cout << "Ближайшие 5 ходов: " << queue.GetUpcomingTurns() << '\n';

    if (const tbs::BaseUnit* current = queue.Next())
    {
        std::cout << "Сейчас ходит: " << current->Describe() << '\n';
        std::cout << "Ближайшие 5 ходов: " << queue.GetUpcomingTurns() << '\n';
    }

    std::ranges::for_each(std::views::iota(0, 4), [&queue](int)
    {
        const tbs::BaseUnit* unit = queue.Next();
        std::cout << "Ходит: " << (unit ? unit->Describe() : std::string{ "нет живых" }) << '\n';
    });

    archer.TakeDamage(archer.GetHealth());
    std::cout << "Лучник погиб, ближайшие ходы: " << queue.GetUpcomingTurns() << '\n';

    queue.SkipDead();
    std::cout << "После SkipDead порядок: ";
    printOrder(queue.GetOrder());

    tower.TakeDamage(tower.GetHealth());
    queue.Remove(tower);
    std::cout << "После Remove башни порядок: ";
    printOrder(queue.GetOrder());

    std::cout << "Оставшиеся ходы: " << queue.GetUpcomingTurns() << '\n';

    return 0;
}