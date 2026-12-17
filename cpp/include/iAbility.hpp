#pragma once

#include <memory>
#include <string>

namespace tbs
{

class IEffectTarget;

class IAbility
{
public:
    virtual ~IAbility() noexcept = default;

    [[nodiscard]] virtual const std::string& GetName() const = 0;
    [[nodiscard]] virtual int GetManaCost() const = 0;
    [[nodiscard]] virtual double GetRange() const = 0;
    [[nodiscard]] virtual bool TargetsAllies() const = 0;
    
    virtual void Apply(IEffectTarget& target) const = 0;
    [[nodiscard]] virtual std::unique_ptr<IAbility> Clone() const = 0;
};

}  // namespace tbs