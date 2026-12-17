#include "archer.hpp"
#include "baseUnit.hpp"
#include "field.hpp"
#include "mage.hpp"
#include "tower.hpp"
#include "warrior.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

int main()
{
    auto field = std::make_shared<tbs::Field>(10);
    std::cout << "Поле " << field->GetSize() << "x" << field->GetSize() << " создано\n";
   
    std::cout << "\n1. Массив unique_ptr<BaseUnit>\n";
    std::vector<std::unique_ptr<tbs::BaseUnit>> units;
    units.push_back(std::make_unique<tbs::Warrior>(1, 1, field, tbs::Side::ePlayer));
    units.push_back(std::make_unique<tbs::Archer>(2, 1, field, tbs::Side::ePlayer));
    units.push_back(std::make_unique<tbs::Mage>(3, 1, field, tbs::Side::ePlayer));
    units.push_back(std::make_unique<tbs::Tower>(8, 8, field, tbs::Side::eEnemy));

    for (const auto& unit : units)
        std::cout << unit->Describe() << '\n';
    
    std::cout <<"\n2. Вирутальный деструктор\n";
    {
        std::unique_ptr<tbs::BaseUnit> temp = std::make_unique<tbs::Tower>(9, 9, field, tbs::Side::eEnemy);
        std::cout << temp->Describe() << "\n";
    }
    std::cout << "Удаление через unique_ptr<BaseUnit> вызвало ~Tower и ~BaseUnit\n";
    
    std::cout <<"\n3. Бой и проверка через базовый интерфейс\n";
    std::cout << "Warrior и Tower — враги: "
              << (units[0]->IsEnemy(*units[3]) ? "да" : "нет") << '\n';
    units[0]->TakeDamage(50);
    std::cout << units[0]->Describe() << '\n';
    std::cout << "Жив после урона: " << (units[0]->IsAlive() ? "да" : "нет") << '\n';
    
    std::cout <<"\n4. Правило пяти: copy и this\n";
     tbs::Warrior warrior(4, 4, field, tbs::Side::ePlayer);
    tbs::Warrior warriorCopy(5, 5, field, tbs::Side::ePlayer);

    warriorCopy = warrior;
    tbs::Warrior& same = warriorCopy;
    warriorCopy = same;   // this == &other: сообщений нет
    std::cout << "После присваиваний: " << warriorCopy.Describe() << '\n';
    
    std::cout <<"\n5. Clone - глубокое копирование\n";
    tbs::Mage mage(3, 3, field, tbs::Side::ePlayer);
    tbs::Warrior target(4, 3, field, tbs::Side::ePlayer);
    target.TakeDamage(120);

    auto mageClone = mage.Clone();
    std::cout << "Оригинал: " << mage.Describe() << '\n';
    std::cout << "Клон:     " << mageClone->Describe() << '\n';

    mage.CastActiveAbility(target);

    const auto& clonedMage = dynamic_cast<const tbs::Mage&>(*mageClone);
    std::cout << "После лечения: мана оригинала " << mage.GetMana()
              << ", клона " << clonedMage.GetMana() << '\n';
    
    std::cout <<"\n6. Перемещение\n";
     tbs::Mage movable(6, 6, field, tbs::Side::ePlayer);
    tbs::Mage moved(std::move(movable));
    std::cout << "Перемещённый: " << moved.Describe() << '\n';
    std::cout << "Мана источника после перемещения: " << movable.GetMana() << '\n';
    
    std::cout <<"\n7. Работа со std::string\n";
    const std::string info = warriorCopy.Describe();
    const auto comma = info.find(',');
    if (comma != std::string::npos)
        std::cout << "Заголовок: " << info.substr(0, comma) << '\n';

    std::cout << "Описания Warrior и Archer различаются: "
              << (units[0]->Describe() != units[1]->Describe() ? "да" : "нет") << '\n';
    
    std::cout <<"\n8. Статический счетчик\n";
    std::cout << "Создано объектов BaseUnit: "
              << tbs::BaseUnit::GetCreatedCount() << '\n';

    std::cout <<"\n9. Поверхностная копия\n";
    auto sharedName = std::make_shared<std::string>("Исцеление");
    auto shallowCopy = sharedName;          // копия shared_ptr - объект один
    std::cout << "Владельцев: " << sharedName.use_count() << '\n';

    *shallowCopy += " (усиленное)";         // меняем через копию
    std::cout << "Оригинал: " << *sharedName << '\n';
    std::cout << "Копия:    " << *shallowCopy << '\n';
    
    std::cout << "\nКонец main — дальше разрушение объектов\n";
    
    return 0;
}