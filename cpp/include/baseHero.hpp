#pragma once

#include "baseUnit.hpp"
#include "effectType.hpp"
#include "iEffectTarget.hpp"

#include <memory>
#include <span>
#include <vector>

namespace tbs
{

struct ActiveEffect
{
    EffectType m_type{};
    int m_turnsLeft{};
    int m_power{};
};

class BaseHero : public BaseUnit, public IEffectTarget
{
private:
    std::vector<ActiveEffect> m_effects;
    int m_movePoints{};
    int m_actionPoints{};

protected:
    BaseHero(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side);

    BaseHero(const BaseHero&) = default;
    BaseHero(BaseHero&&) noexcept = default;
    BaseHero& operator=(const BaseHero&) = default;
    BaseHero& operator=(BaseHero&&) noexcept = default;

    void SpendActionPoint();

public:
    ~BaseHero() noexcept override;

    [[nodiscard]] bool MoveTo(int x, int y);
    void Heal(int amount);
    void TakeDamage(int damage) override;
    void Attack(BaseUnit& target) override;

    void TakeSpellDamage(int damage) override;
    void HealFromSpell(int amount) override;
    void AddEffect(EffectType type, int turns, int power) override;
    void ClearEffects() override;
    [[nodiscard]] bool HasEffect(EffectType type) const override;

    virtual void BeginTurn();
    void EndTurn();

    [[nodiscard]] int GetMovePoints() const;
    [[nodiscard]] int GetActionPoints() const;
    [[nodiscard]] std::span<const ActiveEffect> GetEffects() const;

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override = 0;
};

}  // namespace tbs