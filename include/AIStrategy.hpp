#pragma once
#include <random>
#include <string>
#include <vector>
#include "Board.hpp"

/**
 * @brief Represents a 2D coordinate on the game board.
 */
struct Coordinate {
    int row;
    int col;

    bool operator==(const Coordinate& other) const {
        return row == other.row && col == other.col;
    }
};

/**
 * @brief Abstract base interface for bot targeting strategies (Strategy Pattern).
 */
class AIStrategy {
public:
    virtual ~AIStrategy() = default;

    /**
     * @brief Selects the next target coordinate to fire at on the opponent's board.
     * @param opponentBoard The board being targeted.
     * @return Selected target coordinate.
     */
    virtual Coordinate chooseTarget(const Board& opponentBoard) = 0;

    /**
     * @brief Informs the AI about the outcome of its previous shot.
     * @param target The coordinate that was shot.
     * @param result The outcome of the shot.
     */
    virtual void notifyShotResult(Coordinate target, ShotResult result) {
        (void)target;
        (void)result;
    }

    /**
     * @brief Returns the human-readable name of the AI strategy.
     */
    virtual std::string getName() const = 0;
};

/**
 * @brief Easy AI strategy that selects unshot cells uniformly at random.
 */
class RandomAI : public AIStrategy {
public:
    /**
     * @brief Constructs a RandomAI with an optional deterministic seed.
     * @param seed Random number generator seed.
     */
    explicit RandomAI(unsigned int seed = std::random_device{}());

    Coordinate chooseTarget(const Board& opponentBoard) override;
    std::string getName() const override;

private:
    std::mt19937 rng_;
};

/**
 * @brief Smarter AI strategy that searches randomly until scoring a hit,
 *        then systematically targets orthogonal neighboring cells until the ship sinks.
 */
class HuntAndTargetAI : public AIStrategy {
public:
    /**
     * @brief Constructs a HuntAndTargetAI with an optional deterministic seed.
     * @param seed Random number generator seed.
     */
    explicit HuntAndTargetAI(unsigned int seed = std::random_device{}());

    Coordinate chooseTarget(const Board& opponentBoard) override;
    void notifyShotResult(Coordinate target, ShotResult result) override;
    std::string getName() const override;

private:
    Coordinate pickRandomUnshot(const Board& opponentBoard);

    std::mt19937 rng_;
    std::vector<Coordinate> targetQueue_;
};