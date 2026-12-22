#pragma once

#include "side.hpp"
#include "position.hpp"

#include <memory>
#include <string>

namespace tbs
{

class Field;

class BaseUnit 
{
private:
    static int s_nextId;
    static int s_createCount;

    int m_id{};
    int m_health{};
    int m_maxHealth{};
    int m_attackDamage{};
    double m_attackRange{};
    int m_posX{};
    int m_posY{};
    std::weak_ptr<Field> m_field{};
    Side m_side{};

protected:
    BaseUnit();
    BaseUnit(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side);
    BaseUnit(const BaseUnit& other);
    BaseUnit(BaseUnit&& other) noexcept;
    BaseUnit& operator=(const BaseUnit& other);
    BaseUnit& operator=(BaseUnit&& other) noexcept;
    
    [[nodiscard]] bool MoveInField(int x, int y);
    [[nodiscard]] bool IsCellFree(int x, int y) const;
    void RestoreHealth(int amount);
public:
    virtual ~BaseUnit() noexcept;

    [[nodiscard]] bool IsAlive() const;
    virtual void TakeDamage(int damage);

    [[nodiscard]] bool IsInRange(int x, int y) const;
    [[nodiscard]] bool CanReach(const BaseUnit& target) const;
    virtual void Attack(BaseUnit& target);
    [[nodiscard]] bool IsEnemy(const BaseUnit& other) const;

    [[nodiscard]] int GetId() const;
    [[nodiscard]] int GetHealth() const;
    [[nodiscard]] int GetMaxHealth() const;
    [[nodiscard]] int GetAttackDamage() const;
    [[nodiscard]] double GetAttackRange() const;
    [[nodiscard]] int GetPosX() const;
    [[nodiscard]] int GetPosY() const;
    [[nodiscard]] Position GetPosition() const;
    [[nodiscard]] Side GetSide() const;
    [[nodiscard]] std::string GetKind() const { return "юнит"; }

    [[nodiscard]] virtual std::unique_ptr<BaseUnit> Clone() const = 0;
    [[nodiscard]] virtual std::string Describe() const = 0;

    [[nodiscard]] static int GetCreatedCount();
    static void ResetIdCounter();
};

std::ostream& operator<<(std::ostream& out, const BaseUnit& unit);

}  // namespace tbs