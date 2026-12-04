#pragma once

#include "side.hpp"
#include <vector>
#include <memory>

namespace tbs
{

class Unit;
class Field;

class Squad
{
private:
    std::vector<std::unique_ptr<Unit>> m_units{};
    Side m_side{};
    std::weak_ptr<Field> m_field{};

public:
    Squad(Side side, std::weak_ptr<Field> field);
    ~Squad();

    [[nodiscard]] Unit& CreateUnit(int x, int y, int maxHealth, int attackDamage, double attackRange);
    [[nodiscard]] bool HasAliveUnits() const;
    [[nodiscard]] bool Contains(const Unit* unit) const;
    [[nodiscard]] const std::vector<std::unique_ptr<Unit>>& GetUnits() const;

    Squad(const Squad&) = delete;
    Squad& operator=(const Squad&) = delete;
};

}  // namespace tbs
