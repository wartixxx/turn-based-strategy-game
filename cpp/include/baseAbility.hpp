#pragma once

#include "iAbility.hpp"
#include <string>
#include <utility>

namespace tbs 
{

class BaseAbility : public IAbility
{
private:
    std::string m_name;
    int m_manaCost{};
    double m_range{};
    bool m_targetsAllies{};

protected:
    BaseAbility(std::string name, int manaCost, double range, bool targetsAllies)
        : m_name{ std::move(name) }
        , m_manaCost{ manaCost }
        , m_range{ range }
        , m_targetsAllies{ targetsAllies }
        {}

    BaseAbility(const BaseAbility&) = default;
    BaseAbility(BaseAbility&&) noexcept = default;
    BaseAbility& operator=(const BaseAbility&) = default;
    BaseAbility& operator=(BaseAbility&&) noexcept = default;

public:
    ~BaseAbility() noexcept override = default;
    
    [[nodiscard]] const std::string& GetName() const override { return m_name; }
    [[nodiscard]] int GetManaCost() const override { return m_manaCost; }
    [[nodiscard]] double GetRange() const override { return m_range; }
    [[nodiscard]] bool TargetsAllies() const override { return m_targetsAllies; }
};

}  // namespace tbs