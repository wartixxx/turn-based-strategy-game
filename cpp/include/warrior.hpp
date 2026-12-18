#pragma once

#include "baseHero.hpp"

#include <memory>
#include <string>

namespace tbs
{

class Warrior final : public BaseHero
{
public:
    Warrior(int x, int y, std::weak_ptr<Field> field, Side side);

    Warrior(const Warrior&) = default;
    Warrior(Warrior&&) noexcept = default;
    Warrior& operator=(const Warrior&) = default;
    Warrior& operator=(Warrior&&) noexcept = default;

    ~Warrior() noexcept override;

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::string GetKind() const { return "воин"; }
};

}  // namespace tbs