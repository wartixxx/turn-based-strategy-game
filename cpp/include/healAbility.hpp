#pragma once

#include "iAbility.hpp"
#include "iEffectTarget.hpp"
#include <baseAbility.hpp>

namespace tbs 
{

class HealAbility final : public BaseAbility
{
private:
    int m_healPower{};

public:
    HealAbility();

    [[nodiscard]] std::unique_ptr<IAbility> Clone() const override;
    void Apply(IEffectTarget& target) const override;
};

} // namespace tbs