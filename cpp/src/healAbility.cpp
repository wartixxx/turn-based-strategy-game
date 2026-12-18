#include "iAbility.hpp"
#include <healAbility.hpp>



namespace tbs
{

HealAbility::HealAbility()
    : BaseAbility("Исцеление", 70, 4.0, true )
    , m_healPower{ 60 }
    {}

void HealAbility::Apply(IEffectTarget &target) const
{
    target.HealFromSpell(m_healPower);
    target.ClearEffects();
}

std::unique_ptr<IAbility> HealAbility::Clone() const
{
    return std::make_unique<HealAbility>(*this);
}

}  //namespace tbs