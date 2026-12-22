#pragma once

#include "baseHero.hpp"
#include "iAbility.hpp"

#include <memory>
#include <string>
#include <vector>

namespace tbs
{
class Mage final : public BaseHero
{
private:
    int m_mana{};
    int m_maxMana{};
    std::unique_ptr<IAbility> m_ability;
    std::string m_lastAbilityName;

public:
    Mage(int x, int y, std::weak_ptr<Field> field, Side side);

    Mage(const Mage& other);
    Mage(Mage&& other) noexcept;
    Mage& operator=(const Mage& other);
    Mage& operator=(Mage&& other) noexcept;

    ~Mage() noexcept override;

    [[nodiscard]] int GetMana() const;
    [[nodiscard]] int GetMaxMana() const;
    [[nodiscard]] const IAbility* GetAbility() const;
    [[nodiscard]] std::string GetAbilityName() const;

    void BeginTurn() override;
    void SelectAbility(std::unique_ptr<IAbility> ability);
    static std::vector<std::unique_ptr<IAbility>> GetAvailableAbilities();
    void CastActiveAbility(BaseUnit& target);
    void RestoreMana();

    [[nodiscard]] std::unique_ptr<BaseUnit> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::string GetKind() const { return "маг"; }
};

}  //namespace tbs
