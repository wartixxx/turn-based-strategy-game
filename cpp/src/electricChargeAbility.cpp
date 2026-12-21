#include "electricChargeAbility.hpp"
#include "effectType.hpp"
#include "iEffectTarget.hpp"

#include <memory>

namespace tbs
{

ElectricChargeAbility::ElectricChargeAbility()
    : BaseAbility("Электрический заряд", 50, 3.0, false)
    , m_damage{ 40 }
{}

void ElectricChargeAbility::Apply(IEffectTarget& target) const
{
    target.TakeSpellDamage(m_damage);
    target.AddEffect(EffectType::eWeakness, 1, 0);
}

std::unique_ptr<IAbility> ElectricChargeAbility::Clone() const
{
    return std::make_unique<ElectricChargeAbility>(*this);
}

}  // namespace tbs