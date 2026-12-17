#include "archer.hpp"
#include "baseUnit.hpp"
#include "effectType.hpp"
#include "field.hpp"
#include "freezeAbility.hpp"
#include "gameError.hpp"
#include "healAbility.hpp"
#include "iAbility.hpp"
#include "iEffectTarget.hpp"
#include "mage.hpp"
#include "tower.hpp"
#include "warrior.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace 
{

void PrintAbility(const tbs::IAbility& ability)
{
    std::cout << "  " << ability.GetName()
              << ": мана " << ability.GetManaCost()
              << ", дальность " << ability.GetRange()
              << ", цель — "
              << (ability.TargetsAllies() ? "союзник" : "враг") << '\n';
}

void ApplyAbility(const tbs::IAbility& ability, tbs::IEffectTarget& target)
{
    std::cout << "  применяем «" << ability.GetName() << "»\n";
    ability.Apply(target);
}

} // namespace

int main()
{
    auto field = std::make_shared<tbs::Field>(10);
    std::cout << "Поле " << field->GetSize() << "x" << field->GetSize() << " создано\n";

    std::cout << "\n1. Интерфейс IAbility и его реализации\n";
    std::unique_ptr<tbs::IAbility> healAbility = std::make_unique<tbs::HealAbility>();
    std::unique_ptr<tbs::IAbility> freezeAbility = std::make_unique<tbs::FreezeAbility>();
    PrintAbility(*healAbility);
    PrintAbility(*freezeAbility);

    std::cout << "\n2. Код, работающий через интерфейсы\n";
    tbs::Warrior warrior(1, 1, field, tbs::Side::ePlayer);
    tbs::Mage mage(2, 1, field, tbs::Side::ePlayer);
    tbs::Archer archer(1, 3, field, tbs::Side::ePlayer);
    tbs::Warrior enemy(2, 2, field, tbs::Side::eEnemy);
    tbs::Warrior enemy2(3, 2, field, tbs::Side::eEnemy);
    tbs::Tower tower(8, 8, field, tbs::Side::eEnemy);

    warrior.TakeDamage(100);
    enemy.TakeDamage(20);

    ApplyAbility(*healAbility, warrior);
    std::cout << "  Warrior после лечения: HP " << warrior.GetHealth() << '\n';

    ApplyAbility(*freezeAbility, enemy);
    std::cout << "  враг после обморожения: HP " << enemy.GetHealth() << '\n';

    std::cout << "\n3. Множественное наследование: BaseHero : BaseUnit, IEffectTarget\n";
    tbs::IEffectTarget& asTarget = warrior;
    asTarget.HealFromSpell(10);
    std::cout << "  Warrior через IEffectTarget: HP " << warrior.GetHealth() << '\n';

    std::cout << "\n4. Раннее и позднее связывание\n";
    std::vector<tbs::BaseUnit*> units{ &warrior, &archer, &mage, &tower };
    tbs::BaseUnit* unitPtr = &mage;

    std::cout << "  BaseUnit*: GetKind()  = " << unitPtr->GetKind()
              << "  (раннее, по типу указателя)\n";
    std::cout << "  BaseUnit*: Describe() = " << unitPtr->Describe()
              << "  (позднее, по типу объекта)\n";
    std::cout << "  Mage напрямую: GetKind() = " << mage.GetKind() << '\n';

    for (tbs::BaseUnit* unit : units)
        std::cout << "  #" << unit->GetId()
                  << " GetKind(): " << unit->GetKind()
                  << " | Describe(): " << unit->Describe() << '\n';

    std::cout << "\n5. dynamic_cast: кому можно применять способность\n";
    for (tbs::BaseUnit* unit : units)
    {
        if (dynamic_cast<tbs::IEffectTarget*>(unit))
            std::cout << "  #" << unit->GetId() << ": цель способности доступна\n";
        else
            std::cout << "  #" << unit->GetId() << ": не цель способности\n";
    }

    std::cout << "\n6. Конфигурирование объекта поведения\n";
    std::cout << "  по умолчанию: " << mage.Describe() << '\n';

    archer.TakeDamage(80);
    archer.AddEffect(tbs::EffectType::eWeakness, 2, 0);
    std::cout << "  Archer до лечения: HP " << archer.GetHealth()
              << ", бессилие: "
              << (archer.HasEffect(tbs::EffectType::eWeakness) ? "да" : "нет") << '\n';

    mage.CastActiveAbility(archer);
    std::cout << "  Archer после лечения: HP " << archer.GetHealth()
              << ", бессилие: "
              << (archer.HasEffect(tbs::EffectType::eWeakness) ? "да" : "нет") << '\n';
    std::cout << "  мана мага: " << mage.GetMana() << '\n';

    std::cout << "  динамическая замена способности:\n";
    mage.SelectAbility(std::make_unique<tbs::FreezeAbility>());
    std::cout << "  теперь: " << mage.Describe() << '\n';

    mage.CastActiveAbility(enemy);
    std::cout << "  враг #" << enemy.GetId() << ": HP " << enemy.GetHealth()
              << ", оковы: "
              << (enemy.HasEffect(tbs::EffectType::eRoots) ? "да" : "нет") << '\n';

    enemy.BeginTurn();
    std::cout << "  шаг в оковах: "
              << (enemy.MoveTo(3, 3) ? "удалось" : "запрещено") << '\n';
    enemy.EndTurn();
    std::cout << "  после EndTurn оковы: "
              << (enemy.HasEffect(tbs::EffectType::eRoots) ? "да" : "нет") << '\n';
    std::cout << "  шаг после снятия оков: "
              << (enemy.MoveTo(3, 3) ? "удалось" : "запрещено") << '\n';

    std::cout << "\n7. Исключения\n";
    mage.RestoreMana();
    std::cout << "  мана после RestoreMana: " << mage.GetMana() << '\n';

    try
    {
        mage.CastActiveAbility(enemy2);           // «Обморожение» подряд
    }
    catch (const tbs::SameAbilityTwice& error)
    {
        std::cout << "  SameAbilityTwice: " << error.what() << '\n';
    }
    catch (const tbs::GameError& error)
    {
        std::cout << "  GameError: " << error.what() << '\n';
    }

    mage.SelectAbility(std::make_unique<tbs::HealAbility>());
    mage.RestoreMana();
    try
    {
        mage.CastActiveAbility(archer);           // маны мало
    }
    catch (const tbs::NotEnoughMana& error)
    {
        std::cout << "  NotEnoughMana: " << error.what() << '\n';
    }

    mage.RestoreMana();
    mage.RestoreMana();
    archer.TakeDamage(50);
    try
    {
        mage.CastActiveAbility(archer);           // успешное лечение
    }
    catch (const tbs::GameError& error)
    {
        std::cout << "  GameError: " << error.what() << '\n';
    }
    std::cout << "  после успешного лечения: мана " << mage.GetMana()
              << ", HP лучника " << archer.GetHealth() << '\n';

    tbs::Warrior farEnemy(9, 9, field, tbs::Side::eEnemy);
    mage.SelectAbility(std::make_unique<tbs::FreezeAbility>());
    try
    {
        mage.CastActiveAbility(farEnemy);         // слишком далеко
    }
    catch (const tbs::TargetOutOfRange& error)
    {
        std::cout << "  TargetOutOfRange: " << error.what() << '\n';
    }
    catch (const tbs::GameError& error)
    {
        std::cout << "  GameError: " << error.what() << '\n';
    }

    try
    {
        mage.CastActiveAbility(tower);            // башня — не герой
    }
    catch (const tbs::InvalidTarget& error)
    {
        std::cout << "  InvalidTarget: " << error.what() << '\n';
    }
    catch (const tbs::GameError& error)
    {
        std::cout << "  GameError: " << error.what() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cout << "  std::exception: " << error.what() << '\n';
    }

    mage.SelectAbility(std::make_unique<tbs::HealAbility>());
    try
    {
        mage.CastActiveAbility(enemy);            // лечить врага нельзя
    }
    catch (const tbs::InvalidTarget& error)
    {
        std::cout << "  InvalidTarget: " << error.what() << '\n';
    }
    catch (const tbs::GameError& error)
    {
        std::cout << "  GameError: " << error.what() << '\n';
    }

    mage.SelectAbility(std::make_unique<tbs::FreezeAbility>());
    enemy2.TakeDamage(1000);
    try
    {
        mage.CastActiveAbility(enemy2);           // цель мертва
    }
    catch (const tbs::InvalidTarget& error)
    {
        std::cout << "  InvalidTarget: " << error.what() << '\n';
    }

    mage.AddEffect(tbs::EffectType::eStun, 1, 0);
    try
    {
        mage.CastActiveAbility(archer);           // маг оглушён
    }
    catch (const tbs::HeroCannotAct& error)
    {
        std::cout << "  HeroCannotAct: " << error.what() << '\n';
    }
    mage.EndTurn();

    std::cout << "\nКонец main\n";
    return 0;
}