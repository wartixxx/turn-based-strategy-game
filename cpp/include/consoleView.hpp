#pragma once

#include <string>
#include <vector>

namespace tbs
{

class Battle;

struct LogLine
{
    std::string m_text;
    bool m_enemy{ false };
};

class ConsoleView
{
public:
    explicit ConsoleView(int levelNumber = 1, bool useColor = true);

    void Draw(const Battle& battle, const std::vector<LogLine>& log) const;

private:
    int m_levelNumber{ 1 };
    bool m_useColor{ true };
};

}  // namespace tbs