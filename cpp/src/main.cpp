#include "baseHero.hpp"
#include "baseUnit.hpp"
#include "battle.hpp"
#include "consoleView.hpp"
#include "gameError.hpp"
#include "level.hpp"
#include "levelLoader.hpp"
#include "mage.hpp"
#include "squad.hpp"

#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#ifndef LEVELS_DIR
#define LEVELS_DIR "cpp/levels"
#endif

namespace
{

constexpr std::size_t kMaxLogLines = 8;
constexpr int kLevelCount = 2;

std::string CaptureOutput(const std::function<void()>& action)
{
    std::cout.flush();

    std::ostringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());

    try
    {
        action();
        std::cout.flush();
    }
    catch (...)
    {
        std::cout.rdbuf(old);
        throw;
    }

    std::cout.rdbuf(old);
    return buffer.str();
}

void AppendLog(std::vector<tbs::LogLine>& log, const std::string& text, bool autoTurn = false)
{
    std::istringstream stream{ text };
    std::string line;
    bool lastEnemy = false;

    while (std::getline(stream, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        bool enemy = false;
        if (autoTurn)
        {
            if (line.find("(враг)") != std::string::npos)
                enemy = true;
            else if (line.find("(игрок)") != std::string::npos)
                enemy = false;
            else if (line.rfind("Победа", 0) == 0 || line.rfind("Поражение", 0) == 0)
                enemy = false;
            else if (line.size() >= 2 && line[0] == ' ' && line[1] == ' ')
                enemy = lastEnemy;
        }
        lastEnemy = enemy;

        log.push_back(tbs::LogLine{ line, enemy });
    }

    if (log.size() > kMaxLogLines)
    {
        const auto excess = static_cast<std::ptrdiff_t>(log.size() - kMaxLogLines);
        log.erase(log.begin(), log.begin() + excess);
    }
}

tbs::BaseUnit* FindUnitAny(tbs::Battle& battle, int id)
{
    if (tbs::BaseUnit* unit = battle.GetPlayers().Find(id))
        return unit;
    return battle.GetEnemies().Find(id);
}

int ShowLevelMenu()
{
    std::cout << "\033[2J\033[H";
    std::cout << "=== Выбор уровня ===\n";
    for (int level = 1; level <= kLevelCount; ++level)
        std::cout << level << ". Уровень " << level << '\n';
    std::cout << "0. Выход\n";

    while (true)
    {
        std::cout << "> " << std::flush;
        std::string line;
        if (!std::getline(std::cin, line))
            return 0;

        std::istringstream stream{ line };
        int choice{};
        if (stream >> choice && choice >= 0 && choice <= kLevelCount)
            return choice;

        std::cout << "Введите 0, 1 или 2.\n";
    }
}

int ShowAfterBattleMenu()
{
    std::cout << "\n1. Сыграть ещё раз\n"
              << "2. Выбрать уровень\n"
              << "0. Выход\n";

    while (true)
    {
        std::cout << "> " << std::flush;
        std::string line;
        if (!std::getline(std::cin, line))
            return 0;

        std::istringstream stream{ line };
        int choice{};
        if (stream >> choice && choice >= 0 && choice <= 2)
            return choice;

        std::cout << "Введите 0, 1 или 2.\n";
    }
}

}  // namespace

int main()
{
    using namespace tbs;

    std::unique_ptr<Battle> battle;
    std::unique_ptr<Level> level;
    int exitCode = 0;

    try
    {
        int selectedLevel = 0;
        bool chooseLevel = true;

        while (true)
        {
            if (chooseLevel)
            {
                selectedLevel = ShowLevelMenu();
                if (selectedLevel == 0)
                    break;
                chooseLevel = false;
            }

            (void)CaptureOutput([&]
            {
                battle.reset();
                level.reset();
            });

            const std::string levelPath = std::string{ LEVELS_DIR }
                + "/level" + std::to_string(selectedLevel) + ".txt";
            level = std::make_unique<Level>(LoadLevel(levelPath));

            battle = std::make_unique<Battle>(42);
            (void)CaptureOutput([&]
            {
                battle->Start(*level);
            });

            ConsoleView view{ selectedLevel };
            std::vector<LogLine> log;

            bool running = true;

            while (running && !battle->IsFinished())
            {
                while (!battle->IsFinished() && battle->GetCurrentUnit() == nullptr)
                {
                    const std::string output = CaptureOutput([&battle]
                    {
                        battle->NextTurn();
                    });
                    AppendLog(log, output, true);
                }

                if (battle->IsFinished())
                    break;

                bool endTurn = false;

                while (running && !endTurn && !battle->IsFinished())
                {
                    view.Draw(*battle, log);

                    BaseUnit* current = battle->GetCurrentUnit();
                    if (current == nullptr)
                        break;

                    std::cout << "> " << std::flush;

                    std::string commandLine;
                    if (!std::getline(std::cin, commandLine))
                    {
                        running = false;
                        break;
                    }

                    std::istringstream command{ commandLine };
                    std::string action;
                    command >> action;

                    if (action.empty())
                        continue;

                    if (action == "quit" || action == "exit")
                    {
                        running = false;
                        break;
                    }

                    if (action == "end")
                    {
                        const std::string output = CaptureOutput([&battle]
                        {
                            battle->NextTurn();
                        });
                        AppendLog(log, output, true);
                        endTurn = true;
                        continue;
                    }

                    auto* hero = dynamic_cast<BaseHero*>(current);
                    if (hero == nullptr)
                    {
                        AppendLog(log, "Сейчас ходит не герой");
                        continue;
                    }

                    const auto checkVictory = [&battle, &log]
                    {
                        const std::string output = CaptureOutput([&battle]
                        {
                            (void)battle->CheckVictory();
                        });
                        AppendLog(log, output);
                    };

                    if (action == "select")
                    {
                        std::string what;
                        int id{};
                        if (!(command >> what >> id) || what != "ability")
                        {
                            AppendLog(log, "Формат: select ability id");
                            continue;
                        }

                        BaseUnit* target = battle->GetPlayers().Find(id);
                        auto* mage = dynamic_cast<Mage*>(target);
                        if (mage == nullptr)
                        {
                            AppendLog(log, "Маг игрока #" + std::to_string(id) + " не найден");
                            continue;
                        }
                        if (!mage->IsAlive())
                        {
                            AppendLog(log, "Маг #" + std::to_string(id) + " мёртв");
                            continue;
                        }

                        auto abilities = Mage::GetAvailableAbilities();
                        std::cout << "\nСпособности для " << mage->Describe() << ":\n";
                        for (std::size_t i = 0; i < abilities.size(); ++i)
                        {
                            const IAbility& ability = *abilities[i];
                            std::cout << "  " << (i + 1) << ". " << ability.GetName()
                                      << " | мана " << ability.GetManaCost()
                                      << " | дальность " << ability.GetRange()
                                      << " | " << (ability.TargetsAllies() ? "союзник" : "враг") << '\n';
                        }
                        std::cout << "Введите номер способности: " << std::flush;

                        std::string choiceLine;
                        if (!std::getline(std::cin, choiceLine))
                        {
                            running = false;
                            break;
                        }

                        std::istringstream choiceStream{ choiceLine };
                        int choice{};
                        if (!(choiceStream >> choice) || choice < 1
                            || static_cast<std::size_t>(choice) > abilities.size())
                        {
                            AppendLog(log, "Неверный номер способности");
                            continue;
                        }

                        auto ability = std::move(abilities[static_cast<std::size_t>(choice - 1)]);
                        const std::string output = CaptureOutput([&]
                        {
                            mage->SelectAbility(std::move(ability));
                        });
                        AppendLog(log, output);
                        continue;
                    }

                    if (action == "move")
                    {
                        int x{};
                        int y{};
                        if (!(command >> x >> y))
                        {
                            AppendLog(log, "Формат: move x y");
                            continue;
                        }

                        bool moved = false;
                        const std::string output = CaptureOutput([&]
                        {
                            moved = hero->MoveTo(x, y);
                        });
                        AppendLog(log, output);

                        if (moved)
                        {
                            AppendLog(log, "#" + std::to_string(hero->GetId())
                                + " переместился в (" + std::to_string(x) + "," + std::to_string(y) + ")");
                            checkVictory();
                        }
                        else if (output.empty())
                        {
                            AppendLog(log, "Перемещение не выполнено");
                        }
                        continue;
                    }

                    if (action == "attack")
                    {
                        int id{};
                        if (!(command >> id))
                        {
                            AppendLog(log, "Формат: attack id");
                            continue;
                        }

                        BaseUnit* target = battle->GetEnemies().Find(id);
                        if (target == nullptr)
                        {
                            AppendLog(log, "Вражеский юнит #" + std::to_string(id) + " не найден");
                            continue;
                        }

                        try
                        {
                            const std::string output = CaptureOutput([&]
                            {
                                hero->Attack(*target);
                            });
                            AppendLog(log, output);
                            checkVictory();
                        }
                        catch (const GameError& error)
                        {
                            AppendLog(log, error.what());
                        }
                        continue;
                    }

                    if (action == "cast")
                    {
                        int id{};
                        if (!(command >> id))
                        {
                            AppendLog(log, "Формат: cast id");
                            continue;
                        }

                        auto* mage = dynamic_cast<Mage*>(hero);
                        if (mage == nullptr)
                        {
                            AppendLog(log, "Текущий герой не маг");
                            continue;
                        }

                        BaseUnit* target = FindUnitAny(*battle, id);
                        if (target == nullptr)
                        {
                            AppendLog(log, "Юнит #" + std::to_string(id) + " не найден");
                            continue;
                        }

                        try
                        {
                            const std::string output = CaptureOutput([&]
                            {
                                mage->CastActiveAbility(*target);
                            });
                            AppendLog(log, output);
                            checkVictory();
                        }
                        catch (const GameError& error)
                        {
                            AppendLog(log, error.what());
                        }
                        continue;
                    }

                    AppendLog(log, "Неизвестная команда: " + action);
                }
            }

            if (!running)
            {
                chooseLevel = true;
                continue;
            }

            if (battle->IsFinished())
            {
                view.Draw(*battle, log);

                if (battle->GetWinner() == Side::ePlayer)
                    std::cout << "\n=== ПОБЕДА ИГРОКА ===\n";
                else if (battle->GetWinner() == Side::eEnemy)
                    std::cout << "\n=== ПОРАЖЕНИЕ ===\n";
                else
                    std::cout << "\n=== БОЙ ЗАВЕРШЁН ===\n";

                const int choice = ShowAfterBattleMenu();
                if (choice == 0)
                    break;
                if (choice == 2)
                    chooseLevel = true;
            }
        }
    }
    catch (const std::exception& error)
    {
        std::cout << "Ошибка: " << error.what() << '\n';
        exitCode = 1;
    }

    std::cout.flush();

    std::ostringstream sink;
    std::streambuf* old = std::cout.rdbuf(sink.rdbuf());
    battle.reset();
    level.reset();
    std::cout.rdbuf(old);

    return exitCode;
}
