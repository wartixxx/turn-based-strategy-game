#include "levelLoader.hpp"

#include "gameError.hpp"

#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace
{

std::string Trim(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return {};

    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

tbs::Side ParseSide(const std::string& value, int lineNumber)
{
    if (value == "player")
        return tbs::Side::ePlayer;
    if (value == "enemy")
        return tbs::Side::eEnemy;

    throw tbs::InvalidLevelFile("строка " + std::to_string(lineNumber)
        + ": неизвестная сторона «" + value + "»");
}

tbs::UnitKind ParseKind(const std::string& value, int lineNumber)
{
    if (value == "warrior")
        return tbs::UnitKind::eWarrior;
    if (value == "archer")
        return tbs::UnitKind::eArcher;
    if (value == "mage")
        return tbs::UnitKind::eMage;
    if (value == "tower")
        return tbs::UnitKind::eTower;

    throw tbs::InvalidLevelFile("строка " + std::to_string(lineNumber)
        + ": неизвестный тип юнита «" + value + "»");
}

}  // namespace

namespace tbs
{

Level LoadLevel(const std::string& path)
{
    std::ifstream input{ path };
    if (!input)
        throw InvalidLevelFile("не удалось открыть файл: " + path);

    std::optional<int> fieldSize;
    std::optional<int> difficulty;
    std::vector<UnitSpawn> spawns;

    std::string rawLine;
    int lineNumber = 0;

    while (std::getline(input, rawLine))
    {
        ++lineNumber;

        if (const auto comment = rawLine.find('#'); comment != std::string::npos)
            rawLine.erase(comment);

        const std::string line = Trim(rawLine);
        if (line.empty())
            continue;

        std::istringstream stream{ line };
        std::string command;
        stream >> command;

        if (command == "size")
        {
            int value{};
            if (!(stream >> value))
                throw InvalidLevelFile("строка " + std::to_string(lineNumber)
                    + ": ожидается size <число>");
            if (fieldSize)
                throw InvalidLevelFile("строка " + std::to_string(lineNumber)
                    + ": размер поля уже задан");
            fieldSize = value;
        }
        else if (command == "difficulty")
        {
            int value{};
            if (!(stream >> value))
                throw InvalidLevelFile("строка " + std::to_string(lineNumber)
                    + ": ожидается difficulty <число>");
            if (difficulty)
                throw InvalidLevelFile("строка " + std::to_string(lineNumber)
                    + ": сложность уже задана");
            difficulty = value;
        }
        else if (command == "spawn")
        {
            std::string sideValue;
            std::string kindValue;
            int x{};
            int y{};

            if (!(stream >> sideValue >> kindValue >> x >> y))
                throw InvalidLevelFile("строка " + std::to_string(lineNumber)
                    + ": ожидается spawn <сторона> <тип> <x> <y>");

            spawns.push_back(UnitSpawn{
                ParseSide(sideValue, lineNumber),
                ParseKind(kindValue, lineNumber),
                x,
                y,
            });
        }
        else
        {
            throw InvalidLevelFile("строка " + std::to_string(lineNumber)
                + ": неизвестная команда «" + command + "»");
        }
    }

    if (!fieldSize)
        throw InvalidLevelFile("не задан размер поля (size)");
    if (!difficulty)
        throw InvalidLevelFile("не задана сложность (difficulty)");

    return Level{ *fieldSize, *difficulty, std::move(spawns) };
}

}  // namespace tbs