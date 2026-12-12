#include "baseHero.hpp"

#include <iostream>
#include <memory>
#include <utility>

namespace tbs
{

BaseHero::BaseHero(int maxHealth, int attackDamage, double attackRange, int posX, int posY, std::weak_ptr<Field> field, Side side)
    : BaseUnit(maxHealth, attackDamage, attackRange, posX, posY, std::move(field), side)
{
    std::cout << "BaseHero создан\n";
}

BaseHero::~BaseHero()
{
    std::cout << "BaseHero уничтожен\n";
}

bool BaseHero::MoveTo(int x, int y)
{
    if (!IsAlive())
        return false;
    //проверки очков перемещения и эффекта оковы позже
    return MoveInField(x, y);
}

void BaseHero::Heal(int amount)
{
    if (!IsAlive())
        return;
    RestoreHealth(amount);
}

std::string BaseHero::Describe() const
{
    return BaseUnit::CommonInfo()
        + ", урон " + std::to_string(GetAttackDamage())
        + ", дальность " + std::to_string(GetAttackRange());
}

}  // namespace tbs