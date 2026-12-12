#pragma once

#include <string>
#include <utility>

namespace tbs
{

class Spell
{
private:
    std::string m_name;
    int m_manaCost{};
    int m_power{};

public:
    Spell(std::string name, int manaCost, int power)
        : m_name{ std::move(name) }
        , m_manaCost{ manaCost }
        , m_power{ power }
        {}

    [[nodiscard]] const std::string& GetName() const { return m_name; }
    [[nodiscard]] int GetManaCost() const { return m_manaCost; }
    [[nodiscard]] int GetPower() const { return m_power; }
};

}  // namespace tbs