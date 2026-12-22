#pragma once

#include "side.hpp"
#include "turnQueue.hpp"

#include <memory>
#include <optional>
#include <span>

namespace tbs
{

class BaseHero;
class BaseUnit;
class Field;
class Level;
class Mage;
class Squad;
class Tower;

class Battle
{
private:
    std::shared_ptr<Field> m_field{};
    std::unique_ptr<Squad> m_players{};
    std::unique_ptr<Squad> m_enemies{};
    TurnQueue m_queue{};
    const Level* m_level{ nullptr };
    BaseUnit* m_current{ nullptr };
    int m_seed{};
    bool m_finished{ true };
    std::optional<Side> m_winner{};

    [[nodiscard]] const Squad& AlliesOf(Side side) const;
    [[nodiscard]] const Squad& OpponentsOf(Side side) const;

    void TakeTowerTurn(Tower& tower);
    void MoveAiToward(BaseHero& hero, const BaseUnit& target);
    bool TryAiAbility(Mage& mage);
    void TakeAiTurn(BaseHero& hero);

public:
    explicit Battle(int seed);
    ~Battle();

    Battle(const Battle&) = delete;
    Battle& operator=(const Battle&) = delete;

    void Initialize(int fieldSize);
    void Start(const Level& level);
    void NextTurn();

    [[nodiscard]] std::optional<Side> CheckVictory();
    [[nodiscard]] bool IsFinished() const;

    [[nodiscard]] Squad& GetPlayers();
    [[nodiscard]] const Squad& GetPlayers() const;
    [[nodiscard]] Squad& GetEnemies();
    [[nodiscard]] const Squad& GetEnemies() const;
    [[nodiscard]] Field& GetField();
    [[nodiscard]] const Field& GetField() const;
    [[nodiscard]] TurnQueue& GetQueue();
    [[nodiscard]] const TurnQueue& GetQueue() const;
    [[nodiscard]] BaseUnit* GetCurrentUnit();
    [[nodiscard]] const BaseUnit* GetCurrentUnit() const;
    [[nodiscard]] int GetSeed() const;
    [[nodiscard]] const Level* GetLevel() const;
    [[nodiscard]] std::optional<Side> GetWinner() const;
};

}  // namespace tbs