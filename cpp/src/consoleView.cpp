#include "consoleView.hpp"

#include "archer.hpp"
#include "baseHero.hpp"
#include "baseUnit.hpp"
#include "battle.hpp"
#include "effectType.hpp"
#include "field.hpp"
#include "level.hpp"
#include "mage.hpp"
#include "squad.hpp"
#include "tower.hpp"
#include "warrior.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace tbs
{

namespace
{

constexpr std::string_view kReset = "\033[0m";
constexpr std::string_view kPlayer = "\033[36m";
constexpr std::string_view kEnemy = "\033[31m";
constexpr std::string_view kCurrent = "\033[1;33m";
constexpr std::string_view kDim = "\033[90m";

std::size_t Utf8Length(std::string_view text)
{
    return static_cast<std::size_t>(std::ranges::count_if(text, [](char symbol)
    {
        return (static_cast<unsigned char>(symbol) & 0xC0) != 0x80;
    }));
}

std::string PadRight(std::string_view text, std::size_t width)
{
    std::string result{ text };
    const std::size_t length = Utf8Length(text);
    if (length < width)
        result.append(width - length, ' ');
    return result;
}

std::string Colored(std::string_view color, std::string_view text)
{
    std::string result;
    result.reserve(color.size() + text.size() + kReset.size());
    result.append(color);
    result.append(text);
    result.append(kReset);
    return result;
}

std::string UnitTypeName(const BaseUnit& unit)
{
    if (dynamic_cast<const Warrior*>(&unit) != nullptr)
        return "Воин";
    if (dynamic_cast<const Archer*>(&unit) != nullptr)
        return "Лучник";
    if (dynamic_cast<const Mage*>(&unit) != nullptr)
        return "Маг";
    if (dynamic_cast<const Tower*>(&unit) != nullptr)
        return "Башня";
    return "Юнит";
}

char UnitSymbol(const BaseUnit& unit)
{
    char symbol = '?';

    if (dynamic_cast<const Warrior*>(&unit) != nullptr)
        symbol = 'W';
    else if (dynamic_cast<const Archer*>(&unit) != nullptr)
        symbol = 'A';
    else if (dynamic_cast<const Mage*>(&unit) != nullptr)
        symbol = 'M';
    else if (dynamic_cast<const Tower*>(&unit) != nullptr)
        symbol = 'T';

    if (unit.GetSide() == Side::eEnemy)
        symbol = static_cast<char>(std::tolower(static_cast<unsigned char>(symbol)));

    return symbol;
}

std::string UnitCell(const BaseUnit& unit)
{
    return std::string(1, UnitSymbol(unit)) + std::to_string(unit.GetId());
}

std::string HealthText(const BaseUnit& unit)
{
    return std::to_string(unit.GetHealth()) + "/" + std::to_string(unit.GetMaxHealth());
}

std::string ManaText(const BaseUnit& unit)
{
    const auto* mage = dynamic_cast<const Mage*>(&unit);
    if (mage == nullptr)
        return "—";
    return std::to_string(mage->GetMana()) + "/" + std::to_string(mage->GetMaxMana());
}

std::string AbilityText(const BaseUnit& unit)
{
    const auto* mage = dynamic_cast<const Mage*>(&unit);
    if (mage == nullptr || mage->GetAbility() == nullptr)
        return "—";

    const std::string name = mage->GetAbilityName();
    if (name == "Электрический заряд")
        return "Эл. заряд";
    return name;
}

std::string PositionText(const BaseUnit& unit)
{
    return "(" + std::to_string(unit.GetPosX()) + "," + std::to_string(unit.GetPosY()) + ")";
}

std::string EffectsText(const BaseUnit& unit)
{
    const auto* hero = dynamic_cast<const BaseHero*>(&unit);
    if (hero == nullptr)
        return "—";

    const auto effects = hero->GetEffects();
    if (effects.empty())
        return "—";

    std::string result;
    for (const ActiveEffect& effect : effects)
    {
        if (!result.empty())
            result += ", ";

        result += ToString(effect.m_type);
        result += " ";
        result += std::to_string(effect.m_turnsLeft);

        if (effect.m_type == EffectType::ePoison)
        {
            result += "×";
            result += std::to_string(effect.m_power);
        }
    }
    return result;
}

}  // namespace

ConsoleView::ConsoleView(int levelNumber, bool useColor)
    : m_levelNumber{ levelNumber }
    , m_useColor{ useColor }
{
}

void ConsoleView::Draw(const Battle& battle, const std::vector<LogLine>& log) const
{
    std::ostringstream out;

    out << "\033[2J\033[H";

    if (battle.GetLevel() != nullptr)
        out << "=== Уровень " << m_levelNumber << " ===\n";
    else
        out << "=== Бой ===\n";

    out << "Очередь: " << battle.GetQueue().GetUpcomingTurns(6) << '\n';

    const BaseUnit* current = battle.GetCurrentUnit();
    if (current != nullptr)
    {
        out << "Ход: " << current->Describe();
        if (const auto* hero = dynamic_cast<const BaseHero*>(current))
        {
            out << " | перемещение " << hero->GetMovePoints()
                << " | действие " << hero->GetActionPoints();
        }
        out << '\n';
    }
    else
    {
        out << "Ход: автоматический\n";
    }

    out << '\n';

    const Field& field = battle.GetField();
    const int size = field.GetSize();

    std::vector<std::vector<const BaseUnit*>> cells(
        static_cast<std::size_t>(size),
        std::vector<const BaseUnit*>(static_cast<std::size_t>(size), nullptr));

    const auto place = [&cells](const Squad& squad)
    {
        for (const auto& unit : squad.GetUnits())
        {
            if (!unit->IsAlive())
                continue;

            const auto y = static_cast<std::size_t>(unit->GetPosY());
            const auto x = static_cast<std::size_t>(unit->GetPosX());
            cells[y][x] = unit.get();
        }
    };

    place(battle.GetPlayers());
    place(battle.GetEnemies());

    const auto colorize = [this](std::string_view color, std::string_view text)
    {
        return m_useColor ? Colored(color, text) : std::string{ text };
    };

    out << "    ";
    for (int x = 0; x < size; ++x)
        out << PadRight("x" + std::to_string(x), 4);
    out << '\n';

    for (int y = 0; y < size; ++y)
    {
        out << 'y' << std::setw(2) << y << ' ';

        for (int x = 0; x < size; ++x)
        {
            const BaseUnit* unit = cells[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];

            std::string visible;
            std::string color;

            if (unit == nullptr)
            {
                visible = "·";
                color = kDim;
            }
            else
            {
                visible = UnitCell(*unit);
                if (current != nullptr && unit->GetId() == current->GetId())
                {
                    visible.insert(visible.begin(), '>');
                    color = kCurrent;
                }
                else
                {
                    color = unit->GetSide() == Side::ePlayer ? kPlayer : kEnemy;
                }
            }

            out << colorize(color, PadRight(visible, 4));
        }
        out << '\n';
    }

    const auto drawSquad = [&out, current](std::string_view title, const Squad& squad)
    {
        out << "\n=== " << title << " ===\n";
        out << PadRight("#", 3)
            << PadRight("Тип", 9)
            << PadRight("HP", 9)
            << PadRight("Мана", 9)
            << PadRight("Способность", 14)
            << PadRight("Поз.", 7)
            << "Эффекты\n";

        for (const auto& unitPtr : squad.GetUnits())
        {
            const BaseUnit& unit = *unitPtr;
            const bool isCurrent = current != nullptr && unit.GetId() == current->GetId();

            const std::string id = (isCurrent ? ">" : " ") + std::to_string(unit.GetId());

            out << PadRight(id, 3)
                << PadRight(UnitTypeName(unit), 9)
                << PadRight(HealthText(unit), 9)
                << PadRight(ManaText(unit), 9)
                << PadRight(AbilityText(unit), 14)
                << PadRight(PositionText(unit), 7)
                << EffectsText(unit);

            if (!unit.IsAlive())
                out << "  (мёртв)";

            out << '\n';
        }
    };

    drawSquad("Игрок", battle.GetPlayers());
    drawSquad("Противник", battle.GetEnemies());

    out << "\nПоследние события:\n";
    if (log.empty())
    {
        out << "  —\n";
    }
    else
    {
        for (const LogLine& entry : log)
        {
            if (entry.m_enemy)
                out << "  " << Colored(kEnemy, entry.m_text) << '\n';
            else
                out << "  " << entry.m_text << '\n';
        }
    }

    out << "\nКоманды: move x y | attack id | cast id | select ability id | end | quit\n";

    std::cout << out.str() << std::flush;
}

}  // namespace tbs