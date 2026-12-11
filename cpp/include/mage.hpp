#pragma once

#include "baseHero.hpp"
#include "spell.hpp"

#include <memory>
#include <string>

namespace tbs
{
class Mage final : public BaseHero
{
private:
    int m_mana{};
    int m_maxMana{};
    std::unique_ptr<Spell> m_spell;

public:
    Mage(int x, int y, std::weak_ptr<Field> field, Side side);

    Mage(const Mage& other);
    Mage(Mage&& other) noexcept;
    Mage& operator=(const Mage& other);
    Mage& operator=(Mage&& other) noexcept;

    ~Mage() override;

    [[nodiscard]] int GetMana() const;
    [[nodiscard]] int GetMaxMana() const;
    [[nodiscard]] std::string GetSpellName() const;

    bool CastHeal(BaseHero& target);

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override;
    [[nodiscard]] std::string Describe() const override;
};

}  //namespace tbs
