#include "abilityCatalog.hpp"
#include "baseAbility.hpp"
#include "baseUnit.hpp"
#include "field.hpp"
#include "freezeAbility.hpp"
#include "healAbility.hpp"
#include "numericUtils.hpp"
#include "position.hpp"
#include "side.hpp"
#include "squad.hpp"

#include <cstddef>
#include <iostream>
#include <memory>

int main()
{
    std::cout << std::boolalpha;

    auto field = std::make_shared<tbs::Field>(10);
    tbs::Squad players{ tbs::Side::ePlayer, field };
    tbs::Squad enemies{ tbs::Side::eEnemy, field };

    tbs::BaseUnit& warrior = players.CreateWarrior(1, 1);
    tbs::BaseUnit& archer = players.CreateArcher(2, 1);
    tbs::BaseUnit& mage = players.CreateMage(1, 3);
    tbs::BaseUnit& tower = enemies.CreateTower(9, 9);

    warrior.TakeDamage(35);

    std::cout << "\n1. Перегрузка методов Squad::Find\n";
    const tbs::BaseUnit* byId = players.Find(warrior.GetId());
    const tbs::BaseUnit* byPos = players.Find(tbs::Position{ 1, 1 });

    if (byId)
        std::cout << "По id " << warrior.GetId() << ": " << *byId << '\n';
    if (byPos)
        std::cout << "По позиции (1, 1): " << *byPos << '\n';

    std::cout << "Один и тот же объект: " << (byId == byPos) << '\n';
    std::cout << "Несуществующий id: " << (players.Find(9999) == nullptr) << '\n';

    std::cout << "\n2. Перегрузка операторов Position\n";
    tbs::Position a{ 2, 3 };
    tbs::Position b{ 1, 3 };
    tbs::Position step{ 1, 0 };

    std::cout << "a = " << a << ", b = " << b << ", step = " << step << '\n';
    std::cout << "a == b: " << (a == b) << '\n';
    std::cout << "a == Position{2, 3}: " << (a == tbs::Position{ 2, 3 }) << '\n';
    std::cout << "a < b: " << (a < b) << '\n';
    std::cout << "a > b: " << (a > b) << '\n';

    tbs::Position sum = a + step;
    std::cout << "a + step = " << sum << '\n';

    a += step;
    std::cout << "a после += step: " << a << '\n';

    std::cout << "\n3. Вывод объектов иерархии через operator<<\n";
    const tbs::BaseUnit& unit1 = warrior;
    const tbs::BaseUnit& unit2 = archer;
    const tbs::BaseUnit& unit3 = mage;
    const tbs::BaseUnit& unit4 = tower;

    std::cout << unit1 << '\n';
    std::cout << unit2 << '\n';
    std::cout << unit3 << '\n';
    std::cout << unit4 << '\n';

    std::cout << "\n4. Шаблонная функция Percent и концепт Numeric\n";
    std::cout << "Здоровье воина: "
              << tbs::Percent(warrior.GetHealth(), warrior.GetMaxHealth()) << "%\n";
    std::cout << "Целые числа: " << tbs::Percent(3, 12) << "%\n";
    std::cout << "Дробные числа: " << tbs::Percent(2.5, 10.0) << "%\n";

    // Не компилируется: string не удовлетворяет концепту Numeric.
    // tbs::Percent("65", "100");

    std::cout << "\n5. Шаблонный класс AbilityCatalog и шаблонный метод TakeAll\n";
    tbs::AbilityCatalog<tbs::BaseAbility> allAbilities;
    tbs::AbilityCatalog<tbs::HealAbility> healAbilities;
    tbs::AbilityCatalog<tbs::FreezeAbility> freezeAbilities;

    healAbilities.Add(std::make_unique<tbs::HealAbility>());
    freezeAbilities.Add(std::make_unique<tbs::FreezeAbility>());

    std::cout << "Лечебных способностей: " << healAbilities.Size() << '\n';
    std::cout << "Способность лечения: " << healAbilities.At(0).GetName() << '\n';
    std::cout << "Способность обморожения: " << freezeAbilities.At(0).GetName() << '\n';

    allAbilities.TakeAll(healAbilities);
    allAbilities.TakeAll(freezeAbilities);

    std::cout << "В общем каталоге: " << allAbilities.Size() << '\n';
    std::cout << "В каталоге лечения после переноса: " << healAbilities.Size() << '\n';
    std::cout << "В каталоге обморожения после переноса: " << freezeAbilities.Size() << '\n';

    for (std::size_t i = 0; i < allAbilities.Size(); ++i)
        std::cout << "  " << (i + 1) << ". " << allAbilities.At(i).GetName() << '\n';

    // Не компилируется: int не наследник IAbility.
    // tbs::AbilityCatalog<int> numbers;

    // Не компилируется: BaseAbility не наследник HealAbility.
    // healAbilities.TakeAll(allAbilities);

    return 0;
}