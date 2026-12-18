#include "baseHero.hpp"
#include "effectType.hpp"

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <string>

namespace tbs
{

BaseHero::BaseHero(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side)
    : BaseUnit(maxHealth, attackDamage, attackRange, posX, posY, std::move(field), side)
{
    std::cout << "BaseHero создан\n";
}

BaseHero::~BaseHero() noexcept
{
    std::cout << "BaseHero уничтожен\n";
}

bool BaseHero::MoveTo(int x, int y)
{
    if (!IsAlive())
        return false;
    if (HasEffect(EffectType::eRoots))
    {
        std::cout << "  оковы: перемещение запрещено\n";
        return false;
    }
    return MoveInField(x, y);
}

void BaseHero::Heal(int amount)
{
    if (!IsAlive())
        return;
    RestoreHealth(amount);
}

void BaseHero::TakeSpellDamage(int damage)
{
    TakeDamage(damage);
}

void BaseHero::HealFromSpell(int amount)
{
    RestoreHealth(amount);
}

void BaseHero::AddEffect(EffectType type, int turns, int power)
{
    m_effects.push_back({type, turns, power});
    std::cout << " эффект: " << ToString(type) << " (" << turns << " x.)\n";
}

void BaseHero::ClearEffects()
{
    if (m_effects.empty())
        return;
    m_effects.clear();
    std::cout << "  все эффекты сняты\n";
}

bool BaseHero::HasEffect(EffectType type) const
{
    return std::any_of(m_effects.begin(), m_effects.end(),
        [type](const ActiveEffect& effect) { return effect.m_type == type;});
}

void BaseHero::BeginTurn()
{
    if (m_effects.empty())
        return;

    std::cout << "  начало хода героя #" << GetId() << ":\n";

    std::ranges::for_each(m_effects, [this](const ActiveEffect& effect)
    {
        if (effect.m_type != EffectType::ePoison)
            return;

        const int damage = std::min(effect.m_power, GetHealth() - 1);
        if (damage > 0)
        {
            TakeDamage(damage);
            std::cout << " отравление: -" << damage << " HP\n";
        }
        else
        {
            std::cout << " отравление: HP не опускается ниже 1\n";
        }
    });
}

void BaseHero::EndTurn()
{
    if (m_effects.empty())
        return;

    std::ranges::for_each(m_effects, [](ActiveEffect& effect)
    {
        --effect.m_turnsLeft;
        if (effect.m_turnsLeft <= 0)
            std::cout << "  эффект " << ToString(effect.m_type) << " закончился\n";
    });

    std::erase_if(m_effects, [](const ActiveEffect& effect)
    {
        return effect.m_turnsLeft <= 0;
    });
}

std::string BaseHero::Describe() const
{
    return BaseUnit::CommonInfo()
        + ", урон " + std::to_string(GetAttackDamage())
        + ", дальность " + std::to_string(GetAttackRange());
}

}  // namespace tbs