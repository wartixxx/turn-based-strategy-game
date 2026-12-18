#pragma once

#include "baseHero.hpp"

#include <memory>
#include <string>

namespace tbs
{

class Archer final : public BaseHero
{
public:
    Archer(int x, int y, std::weak_ptr<Field> field, Side side);

    Archer(const Archer&) = default;
    Archer(Archer&&) noexcept = default;
    Archer& operator=(const Archer&) = default;
    Archer& operator=(Archer&&) noexcept = default;

    ~Archer() noexcept override;

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::string GetKind() const { return "лучник"; }
};

}  // namespace tbs