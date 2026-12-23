#include "turnQueue.hpp"

#include "baseUnit.hpp"
#include "squad.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
#include <optional>
#include <random>
#include <ranges>
#include <stdexcept>
#include <string>

namespace tbs
{

void TurnQueue::Build(const Squad& players, const Squad& enemies, int seed)
{
    m_order.clear();

    const auto collect = [this](const Squad& squad)
    {
        std::ranges::transform(squad.GetUnits(), std::back_inserter(m_order),
            [](const std::unique_ptr<BaseUnit>& unit)
            {
                return unit->GetId();
            });
    };

    collect(players);
    collect(enemies);

    if (m_order.empty())
        throw std::invalid_argument("TurnQueue::Build: squads have no units");

    m_players = &players;
    m_enemies = &enemies;
    m_seed = seed;

    std::mt19937 generator{ static_cast<std::mt19937::result_type>(seed) };
    std::shuffle(m_order.begin(), m_order.end(), generator);
    m_nextIndex = 0;
    m_currentId.reset();
}

BaseUnit* TurnQueue::Resolve(int id) const
{
    const auto findIn = [id](const Squad* squad) -> BaseUnit*
    {
        if (!squad)
            return nullptr;

        const auto units = squad->GetUnits();
        const auto found = std::ranges::find_if(units,
            [id](const std::unique_ptr<BaseUnit>& unit)
            {
                return unit->GetId() == id;
            });
        return found == units.end() ? nullptr : found->get();
    };

    if (BaseUnit* unit = findIn(m_players))
        return unit;
    return findIn(m_enemies);
}

std::optional<std::size_t> TurnQueue::FindAliveIndex(std::size_t start) const
{
    if (m_order.empty())
        return std::nullopt;

    const auto isAlive = [this](int id)
    {
        const BaseUnit* unit = Resolve(id);
        return unit != nullptr && unit->IsAlive();
    };

    const auto begin = m_order.begin() + static_cast<std::ptrdiff_t>(start % m_order.size());
    auto found = std::ranges::find_if(begin, m_order.end(), isAlive);
    if (found == m_order.end())
        found = std::ranges::find_if(m_order.begin(), begin, isAlive);
    if (found == m_order.end())
        return std::nullopt;

    return static_cast<std::size_t>(std::distance(m_order.begin(), found));
}

BaseUnit* TurnQueue::Next()
{
    const auto index = FindAliveIndex(m_nextIndex);
    if (!index)
    {
        m_currentId.reset();
        return nullptr;
    }

    m_currentId = m_order[*index];
    m_nextIndex = (*index + 1) % m_order.size();
    return Resolve(*m_currentId);
}

void TurnQueue::SkipDead()
{
    if (m_order.empty())
        return;

    const auto isDead = [this](int id)
    {
        const BaseUnit* unit = Resolve(id);
        return unit == nullptr || !unit->IsAlive();
    };

    const auto cursor = m_order.begin() + static_cast<std::ptrdiff_t>(m_nextIndex);
    const auto removedBeforeCursor = static_cast<std::size_t>(
        std::ranges::count_if(m_order.begin(), cursor, isDead));
    std::erase_if(m_order, isDead);

    if (m_order.empty())
    {
        m_nextIndex = 0;
        return;
    }
    m_nextIndex = (m_nextIndex - removedBeforeCursor) % m_order.size();
}

void TurnQueue::Remove(const BaseUnit& unit)
{
    const auto found = std::ranges::find(m_order, unit.GetId());
    if (found == m_order.end())
        return;

    if (m_currentId && *m_currentId == unit.GetId())
        m_currentId.reset();

    const auto index = static_cast<std::size_t>(std::distance(m_order.begin(), found));
    m_order.erase(found);

    if (m_order.empty())
    {
        m_nextIndex = 0;
        return;
    }
    if (index < m_nextIndex)
        --m_nextIndex;
    m_nextIndex %= m_order.size();
}

const std::vector<int>& TurnQueue::GetOrder() const
{
    return m_order;
}

std::string TurnQueue::GetUpcomingTurns(std::size_t count) const
{
    if (count == 0)
        return {};

    std::string result;
    const auto append = [&result](const BaseUnit& unit)
    {
        if (!result.empty())
            result += " -> ";
        result += unit.Describe();
    };

    std::size_t remaining = count;

    if (m_currentId)
    {
        const bool inQueue = std::ranges::find(m_order, *m_currentId) != m_order.end();
        const BaseUnit* current = Resolve(*m_currentId);
        if (inQueue && current != nullptr && current->IsAlive())
        {
            append(*current);
            --remaining;
        }
    }

    std::size_t cursor = m_nextIndex;
    std::ranges::for_each(std::views::iota(std::size_t{ 0 }, remaining), [&](std::size_t)
    {
        const auto index = FindAliveIndex(cursor);
        if (!index)
            return;

        append(*Resolve(m_order[*index]));
        cursor = (*index + 1) % m_order.size();
    });

    return result.empty() ? std::string{ "нет живых" } : result;
}

}  // namespace tbs