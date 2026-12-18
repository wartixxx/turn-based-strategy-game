#include "archer.hpp"
#include "baseHero.hpp"
#include "baseUnit.hpp"
#include "effectType.hpp"
#include "field.hpp"
#include "freezeAbility.hpp"
#include "healAbility.hpp"
#include "mage.hpp"
#include "position.hpp"
#include "side.hpp"
#include "squad.hpp"
#include "tower.hpp"
#include "warrior.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ranges>
#include <string>
#include <variant>
#include <vector>

namespace
{

struct AttackEvent
{
    int m_attackerId{};
    int m_targetId{};
    int m_damage{};
};

struct MoveEvent
{
    int m_unitId{};
    tbs::Position m_to{};
};

struct CastEvent
{
    int m_casterId{};
    std::string m_ability{};
    int m_targetId{};
};

using BattleEvent = std::variant<AttackEvent, MoveEvent, CastEvent>;

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

struct DamageCalculator
{
    std::function<int(const tbs::BaseUnit&, const tbs::BaseUnit&)> m_rule;

    [[nodiscard]] int Calculate(const tbs::BaseUnit& attacker, const tbs::BaseUnit& target) const
    {
        return m_rule(attacker, target);
    }
};

}  // namespace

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

    warrior.TakeDamage(60);
    archer.TakeDamage(30);

    const auto printAll = [](const auto& container)
    {
        std::ranges::for_each(container, [](const auto& element)
        {
            std::cout << element << "; ";
        });
        std::cout << '\n';
    };

    std::cout << "\n1. Отряд игрока\n";
    std::ranges::for_each(players.GetUnits(), [](const std::unique_ptr<tbs::BaseUnit>& unit)
    {
        std::cout << "  " << *unit << '\n';
    });

    std::cout << "\n2. Очередь ходов\n";
    std::list<int> turnQueue{ warrior.GetId(), archer.GetId(), mage.GetId(), tower.GetId() };
    std::cout << "  очередь: ";
    printAll(turnQueue);

    std::vector<int> turnSnapshot;
    std::ranges::copy(turnQueue, std::back_inserter(turnSnapshot));
    std::cout << "  снимок очереди: ";
    printAll(turnSnapshot);

    const auto mageTurn = std::ranges::find(turnQueue, mage.GetId());
    turnQueue.insert(mageTurn, 999);
    std::cout << "  подкрепление #999 перед магом: ";
    printAll(turnQueue);

    std::erase(turnQueue, tower.GetId());
    std::cout << "  после выбывания башни: ";
    printAll(turnQueue);

    const auto units = players.GetUnits();
    std::cout << "  суммарное здоровье отряда: " << tbs::TotalHealth(units) << '\n';
    std::cout << "  здоровье первых двух юнитов: " << tbs::TotalHealth(units.first(2)) << '\n';

    std::cout << "\n3. Бой\n";

    DamageCalculator calculator{
        [](const tbs::BaseUnit& attacker, const tbs::BaseUnit&)
        {
            return attacker.GetAttackDamage();
        }
    };
    const int normalDamage = calculator.Calculate(warrior, tower);

    calculator.m_rule = [](const tbs::BaseUnit& attacker, const tbs::BaseUnit&)
    {
        return attacker.GetAttackDamage() / 2;
    };
    const int weakDamage = calculator.Calculate(warrior, tower);

    calculator.m_rule = [](const tbs::BaseUnit& attacker, const tbs::BaseUnit&)
    {
        return std::max(1, attacker.GetAttackDamage() - 10);
    };
    const int armoredDamage = calculator.Calculate(warrior, tower);

    std::cout << "  урон: обычный " << normalDamage
              << ", при бессилии " << weakDamage
              << ", с защитой 10 " << armoredDamage << '\n';

    const tbs::HealAbility healAbility;
    const tbs::FreezeAbility freezeAbility;

    const std::vector<BattleEvent> events{
        AttackEvent{ warrior.GetId(), tower.GetId(), normalDamage },
        MoveEvent{ archer.GetId(), tbs::Position{ 3, 1 } },
        CastEvent{ mage.GetId(), healAbility.GetName(), warrior.GetId() },
        CastEvent{ mage.GetId(), freezeAbility.GetName(), tower.GetId() },
        AttackEvent{ warrior.GetId(), tower.GetId(), normalDamage },
    };

    std::map<std::string, int> abilityUses;
    std::ranges::for_each(events, [&abilityUses](const BattleEvent& event)
    {
        std::visit(Overloaded{
            [](const AttackEvent& attack)
            {
                std::cout << "  атака: #" << attack.m_attackerId
                          << " → #" << attack.m_targetId
                          << ", урон " << attack.m_damage << '\n';
            },
            [](const MoveEvent& move)
            {
                std::cout << "  перемещение: #" << move.m_unitId
                          << " → " << move.m_to << '\n';
            },
            [&abilityUses](const CastEvent& cast)
            {
                std::cout << "  способность: " << cast.m_ability
                          << " (маг #" << cast.m_casterId
                          << " → #" << cast.m_targetId << ")\n";
                ++abilityUses[cast.m_ability];
            }
        }, event);
    });

    std::cout << "  применения способностей:\n";
    std::ranges::for_each(abilityUses, [](const auto& entry)
    {
        std::cout << "    " << entry.first << ": " << entry.second << '\n';
    });

    const int totalDamage = std::accumulate(events.begin(), events.end(), 0,
        [](int sum, const BattleEvent& event)
        {
            return sum + std::visit([](const auto& concrete)
            {
                if constexpr (requires { concrete.m_damage; })
                    return concrete.m_damage;
                else
                    return 0;
            }, event);
        });
    std::cout << "  суммарный урон: " << totalDamage << '\n';

    std::cout << "\n4. Лечение\n";

    if (const auto* weakest = players.FindWeakest())
        std::cout << "  меньше всего HP у союзника: " << *weakest << '\n';

    if (const auto* strongest = enemies.FindStrongest())
        std::cout << "  больше всего HP у врага: " << *strongest << '\n';

    if (const auto* byId = players.Find(warrior.GetId()))
        std::cout << "  поиск по id " << warrior.GetId() << ": " << *byId << '\n';

    if (const auto* byPos = players.Find(tbs::Position{ 2, 1 }))
        std::cout << "  поиск по позиции (2, 1): " << *byPos << '\n';
    
        const auto healths = players.GetHealths();
    std::cout << "  здоровье отряда: ";
    printAll(healths);

    std::vector<const tbs::BaseUnit*> wounded;
    std::ranges::copy_if(
        players.GetUnits() | std::views::transform([](const auto& unit)
        {
            return unit.get();
        }),
        std::back_inserter(wounded),
        [](const tbs::BaseUnit* unit)
        {
            return unit->IsAlive() && unit->GetHealth() < unit->GetMaxHealth();
        });

    std::ranges::sort(wounded, [](const tbs::BaseUnit* left, const tbs::BaseUnit* right)
    {
        return left->GetHealth() < right->GetHealth();
    });

    std::cout << "  кого лечить первым: ";
    std::ranges::for_each(wounded, [](const tbs::BaseUnit* unit)
    {
        std::cout << "#" << unit->GetId() << "(" << unit->GetHealth() << ") ";
    });
    std::cout << '\n';

    auto aliveIds = players.GetUnits()
        | std::views::filter([](const auto& unit)
          {
              return unit->IsAlive();
          })
        | std::views::transform([](const auto& unit)
          {
              return unit->GetId();
          });
    std::cout << "  живые: ";
    std::ranges::for_each(aliveIds, [](int id)
    {
        std::cout << "#" << id << "; ";
    });
    std::cout << '\n';

    std::cout << "  враги ещё живы: " << enemies.HasAliveUnits() << '\n';

    std::cout << "\n5. Захват переменных\n";

    int healThreshold = 120;
    const auto byValue = [healThreshold](const std::unique_ptr<tbs::BaseUnit>& unit)
    {
        return unit->IsAlive() && unit->GetHealth() < healThreshold;
    };
    const auto byReference = [&healThreshold](const std::unique_ptr<tbs::BaseUnit>& unit)
    {
        return unit->IsAlive() && unit->GetHealth() < healThreshold;
    };
    healThreshold = 160;

    std::cout << "  порог после изменения: " << healThreshold << '\n';
    std::cout << "  раненых при пороге 120 (захват по значению): "
              << std::ranges::count_if(players.GetUnits(), byValue) << '\n';
    std::cout << "  раненых при пороге 160 (захват по ссылке): "
              << std::ranges::count_if(players.GetUnits(), byReference) << '\n';

    if (auto* hero = dynamic_cast<tbs::BaseHero*>(&warrior))
    {
        hero->AddEffect(tbs::EffectType::ePoison, 1, 15);
        hero->BeginTurn();
        hero->EndTurn();
        std::cout << "  отравление после конца хода: "
                  << hero->HasEffect(tbs::EffectType::ePoison) << '\n';
    }

    std::cout << "\n6. Обобщённая лямбда\n";
    std::cout << "  vector<int>: ";
    printAll(healths);
    std::cout << "  list<int>: ";
    printAll(turnQueue);

    return 0;
}