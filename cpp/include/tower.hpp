#pragma once

#include "baseUnit.hpp"

namespace tbs
{

class Tower final : public BaseUnit
{
public:
    Tower(int x, int y, std::weak_ptr<Field> field, Side side);

    Tower(const Tower& other);
    Tower(Tower&& other) noexcept;
    Tower& operator=(const Tower& other);
    Tower& operator=(Tower&& other) noexcept;

    ~Tower() noexcept override;

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::string GetKind() const { return "башня"; }
};

}  // namespace tbs