#include "explosionAbility.hpp"
#include "effectType.hpp"
#include "iEffectTarget.hpp"

#include <memory>

namespace tbs
{

ExplosionAbility::ExplosionAbility()
    : BaseAbility("Взрыв", 100, 3.0, false)
    , m_damage{ 30 }
{}

void ExplosionAbility::Apply(IEffectTarget& target) const
{
    target.TakeSpellDamage(m_damage);
    target.AddEffect(EffectType::eStun, 1, 0);
}

std::unique_ptr<IAbility> ExplosionAbility::Clone() const
{
    return std::make_unique<ExplosionAbility>(*this);
}

}  // namespace tbs