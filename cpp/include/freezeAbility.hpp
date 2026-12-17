#pragma once

#include "baseAbility.hpp"

namespace tbs
{

class FreezeAbility final : public BaseAbility
{
private:
    int m_damage{};

public:
    FreezeAbility();

    [[nodiscard]] std::unique_ptr<IAbility> Clone() const override;
    void Apply(IEffectTarget& target) const override;
};

}  //namespace tbs