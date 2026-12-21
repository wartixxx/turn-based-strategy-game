#pragma once

#include "baseAbility.hpp"

namespace tbs
{

class SnakeBiteAbility final : public BaseAbility
{
private:
    int m_damage{};
    int m_poisonDamage{};
    int m_poisonTurns{};

public:
    SnakeBiteAbility();

    [[nodiscard]] std::unique_ptr<IAbility> Clone() const override;
    void Apply(IEffectTarget& target) const override;
};

}  // namespace tbs