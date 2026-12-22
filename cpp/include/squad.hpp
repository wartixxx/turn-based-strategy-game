#pragma once

#include "position.hpp"
#include "side.hpp"

#include <vector>
#include <memory>
#include <span>


namespace tbs
{

class BaseUnit;
class Field;
class Position;

class Squad
{
private:
    std::vector<std::unique_ptr<BaseUnit>> m_units{};
    Side m_side{};
    std::weak_ptr<Field> m_field{};

public:
    Squad(Side side, std::weak_ptr<Field> field);
    ~Squad() noexcept;

    BaseUnit& CreateWarrior(int x, int y);
    BaseUnit& CreateArcher(int x, int y);
    BaseUnit& CreateMage(int x, int y);
    BaseUnit& CreateTower(int x, int y);
    [[nodiscard]] bool HasAliveUnits() const;
    [[nodiscard]] bool Contains(const BaseUnit* unit) const;
    [[nodiscard]] const BaseUnit* Find(int id) const;
    [[nodiscard]] const BaseUnit* Find(const Position& pos) const;
    [[nodiscard]] BaseUnit* Find(int id);
    [[nodiscard]] BaseUnit* Find(const Position& pos);
    [[nodiscard]] const BaseUnit* FindWeakest() const;
    [[nodiscard]] const BaseUnit* FindStrongest() const;
    [[nodiscard]] std::vector<int> GetHealths() const;
    [[nodiscard]] std::span<const std::unique_ptr<BaseUnit>> GetUnits() const;

    Squad(const Squad&) = delete;
    Squad& operator=(const Squad&) = delete;
};

[[nodiscard]] int TotalHealth(std::span<const std::unique_ptr<BaseUnit>> units);

}  // namespace tbs
