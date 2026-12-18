#pragma once

#include "iAbility.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace tbs
{

template <typename T>
    requires std::derived_from<T, IAbility>
class AbilityCatalog
{
private:
    std::vector<std::unique_ptr<T>> m_abilities{};

public:
    void Add(std::unique_ptr<T> ability)
    {
        if (!ability)
            throw std::invalid_argument("ability must not be null");
        m_abilities.push_back(std::move(ability));
    }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_abilities.size();
    }

    [[nodiscard]] const T& At(std::size_t index) const
    {
        return *m_abilities.at(index);
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_abilities, {});
    }

    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(AbilityCatalog<U>& other)
    {
        for (auto& ability : other.ReleaseAll())
            m_abilities.push_back(std::move(ability));
    }
};

}  // namespace tbs