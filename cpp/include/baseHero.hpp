#pragma once

#include "baseUnit.hpp"

#include <memory>
#include <string>

namespace tbs
{

class BaseHero : public BaseUnit
{
protected:
    BaseHero(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side);

    BaseHero(const BaseHero&) = default;
    BaseHero(BaseHero&&) noexcept = default;
    BaseHero& operator=(const BaseHero&) = default;
    BaseHero& operator=(BaseHero&&) noexcept = default;

public:
    ~BaseHero() override;

    [[nodiscard]] bool MoveTo(int x, int y);
    void Heal(int amount);

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override = 0;
    [[nodiscard]] std::string Describe() const override;
};

}  // namespace tbs