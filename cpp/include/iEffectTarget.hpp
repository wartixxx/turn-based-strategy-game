#pragma once

#include "effectType.hpp"

namespace tbs
{

class IEffectTarget
{
public:
    virtual ~IEffectTarget() noexcept = default;

    virtual void TakeSpellDamage(int damage) = 0;
    virtual void HealFromSpell(int amount) = 0;
    virtual void AddEffect(EffectType type, int turns, int power) = 0;
    virtual void ClearEffects() = 0;
    [[nodiscard]] virtual bool HasEffect(EffectType type) const = 0;
};

}  // namespace tbs