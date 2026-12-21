#include "snakeBiteAbility.hpp"
#include "baseAbility.hpp"
#include "effectType.hpp"
#include "iAbility.hpp"
#include "iEffectTarget.hpp"

#include <memory>
#include <tuple>

namespace tbs
{

SnakeBiteAbility::SnakeBiteAbility()
    : BaseAbility("Укус змеи", 50, 3.0, false)
    , m_damage{ 10 }
    , m_poisonDamage{ 20 }
    , m_poisonTurns{ 3 }
    {}

void SnakeBiteAbility::Apply(IEffectTarget& target) const
{
    target.TakeSpellDamage(m_damage);
    target.AddEffect(EffectType::ePoison, m_poisonTurns, m_poisonDamage);
}

std::unique_ptr<IAbility> SnakeBiteAbility::Clone() const
{
    return std::make_unique<SnakeBiteAbility>(*this);
}

}  //namespace tbs