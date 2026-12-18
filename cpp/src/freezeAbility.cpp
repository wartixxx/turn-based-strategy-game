#include "freezeAbility.hpp"
#include "effectType.hpp"
#include "iEffectTarget.hpp"

namespace tbs
{

FreezeAbility::FreezeAbility()
    : BaseAbility("Обморожение", 60, 3.0, false)
    , m_damage{ 40 }
{
}

void FreezeAbility::Apply(IEffectTarget& target) const
{
    target.TakeSpellDamage(m_damage);
    target.AddEffect(EffectType::eRoots, 1, 0);
}

std::unique_ptr<IAbility> FreezeAbility::Clone() const
{
    return std::make_unique<FreezeAbility>(*this);
}

}  // namespace tbs