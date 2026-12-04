#include "field.hpp"
#include "squad.hpp"
#include "unit.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main()
{
    //Статическая инициализация
    auto field = std::make_shared<tbs::Field>(10);
    std::cout << "Поле " << field->GetSize() << "x" << field->GetSize() << " создано\n";
    
    //Агрегация: поле создано отдельно и передается отряду указателем
    tbs::Squad squad(tbs::Side::ePlayer, field);
    std::cout << "\nДо создания:\n" << "есть живые:" << squad.HasAliveUnits() << ", юнитов: " << squad.GetUnits().size() << "\n";

    //Композиция: юнитов создает отряд
    tbs::Unit& warrior = squad.CreateUnit(2, 3, 200, 30, 1.5);
    tbs::Unit& archer = squad.CreateUnit(3, 3, 150, 20, 4.0);

    std::cout << "\nПосле создания:\n" << " есть живые: " << squad.HasAliveUnits() << ", юнитов: " << squad.GetUnits().size() << "\n";

    for (const auto& unit : squad.GetUnits())
    {
        std::cout << "  HP " << unit->GetHealth() << " на (" << unit->GetPosX() << ", " << unit->GetPosY() << ")\n";
    }

    std::cout << "\n   Проверка правил    \n";
    // 1. Корректное перемещение
    std::cout << "Корректное: MoveTo(4, 3) -> " << warrior.MoveTo(4, 3) << "\n";
    std::cout << "  позиция: (" << warrior.GetPosX() << ", "
          << warrior.GetPosY() << ")\n";

    // 2. Нарушение: за границу поля
    std::cout << "Нарушение: MoveTo(-1, 0) -> " << warrior.MoveTo(-1, 0) << "\n";
    std::cout << "  позиция не изменилась: (" << warrior.GetPosX() << ", "
          << warrior.GetPosY() << ")\n";

    warrior.TakeDamage(1000);

    std::cout << "\n после смерти первого:\n" << "есть живые: " << squad.HasAliveUnits() << ", юнитов: " << squad.GetUnits().size() << "\n";

    archer.TakeDamage(1000);

    std::cout << "\n после смерти второго:\n" << "есть живые: " << squad.HasAliveUnits() << ", юнитов: " << squad.GetUnits().size() << "\n";

    //Динамическая инициализация
    std::cout << "\n Динамическая инициализация\n";
    {
        auto solo = std::make_unique<tbs::Unit>(120, 15, 2.0, 6, 6, field, tbs::Side::eEnemy);
        std::cout << "HP: " << solo->GetHealth() << ", позиция (" << solo->GetPosX() << ", " << solo->GetPosY() << ")\n";
    }  
    std::cout << "Объект удален автоматически\n";

    std::cout << "\n    Динамический массив объектов    \n";
    {
    std::vector<tbs::Field> fields;
    fields.reserve(2);
    fields.emplace_back(10);
    fields.emplace_back(12);

    std::cout << "Поле 0: " << fields[0].GetSize() << "\n";
    std::cout << "Поле 1: " << fields[1].GetSize() << "\n";
    }
    std::cout << "Массив объектов удалён\n";
    
    std::cout << "\n   Массив динамических объектов   \n";
    {
        std::vector<std::unique_ptr<tbs::Field>> fieldPointers;
        fieldPointers.push_back(std::make_unique<tbs::Field>(8));
        fieldPointers.push_back(std::make_unique<tbs::Field>(14));

        for (const auto& f : fieldPointers)
            std::cout << "Поле: " << f->GetSize() << "\n";
    }
    std::cout << "Массив указателей удалён\n";

    static tbs::Field staticField(16);
    std::cout << "Статическое поле: " << staticField.GetSize() << "\n";

    std::cout << "move\n";
    //move
    { 
    auto owner = std::make_unique<tbs::Unit>(100, 10, 1.0, 1, 1, field, tbs::Side::eEnemy);
    auto newOwner = std::move(owner);
    std::cout << "старый пуст: " <<  (owner? "нет" : "да") << "\n";
    }

    //use_count
    std::cout << "use_count\n";
    std::cout << "Владельцев: " << field.use_count() << "\n";
    {
        auto second = field;
        std::cout << "После копии: " << field.use_count() << "\n";
    }
    std::cout << "После блока: " << field.use_count() << "\n";

    std::cout << "weak lock\n";
    //weak lock
    std::weak_ptr<tbs::Field> observer;
    {
        auto temp = std::make_shared<tbs::Field>(5); 
        observer = temp;
        if (auto l = observer.lock())
            std::cout << "жив: " << l->GetSize() << "\n";
    }
    if (auto locked = observer.lock())
        std::cout << "ОШИБКА: объект должен был умереть\n";
    else
        std::cout << "lock() вернул пусто - обработано корректно\n";
   
    return 0;
}