#pragma once

#include "baseAbility.hpp"
#include "baseUnit.hpp"
#include "iAbility.hpp"
#include "iEffectTarget.hpp"

namespace tbs
{

class ExplosionAbility final : public BaseAbility
{
private:
    int m_damage{};

public:
    ExplosionAbility();

    [[nodiscard]] std::unique_ptr<IAbility> Clone() const;
    void Apply(IEffectTarget& target) const override;
};

}  //namespace tbs