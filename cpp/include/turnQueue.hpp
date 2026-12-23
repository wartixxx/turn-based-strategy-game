#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace tbs
{

class BaseUnit;
class Squad;

class TurnQueue
{
private:
    std::vector<int> m_order{};
    std::size_t m_nextIndex{};
    std::optional<int> m_currentId{};
    int m_seed{};
    const Squad* m_players{};
    const Squad* m_enemies{};

    [[nodiscard]] BaseUnit* Resolve(int id) const;
    [[nodiscard]] std::optional<std::size_t> FindAliveIndex(std::size_t start) const;

public:
    void Build(const Squad& players, const Squad& enemies, int seed);
    [[nodiscard]] BaseUnit* Next();
    void SkipDead();
    void Remove(const BaseUnit& unit);

    [[nodiscard]] const std::vector<int>& GetOrder() const;
    [[nodiscard]] std::string GetUpcomingTurns(std::size_t count = 5) const;
};

}  // namespace tbs