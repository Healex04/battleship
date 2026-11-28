#pragma once
#include <memory>
#include <string>
#include <vector>
#include "AIStrategy.hpp"
#include "Board.hpp"
#include "GameObserver.hpp"

/**
 * @brief Coordinates boards, turns, AI strategy, and observer notifications (MVC Controller / Subject).
 */
class Game {
public:
    /**
     * @brief Constructs a new Battleship game session.
     * @param ai Unique pointer to the selected bot AI strategy.
     * @param boardSize Side length of both boards (defaults to 10x10).
     */
    explicit Game(std::unique_ptr<AIStrategy> ai, int boardSize = 10);

    /**
     * @brief Registers an observer to receive combat and game-over events.
     * @param observer Non-owning pointer to an IGameObserver instance.
     */
    void addObserver(IGameObserver* observer);

    /**
     * @brief Randomly deploys the standard fleet on the player's board.
     * @param seed Random seed for deployment.
     * @return true if deployment succeeded.
     */
    bool deployPlayerFleetRandomly(unsigned int seed);

    /**
     * @brief Randomly deploys the standard fleet on the enemy's board.
     * @param seed Random seed for deployment.
     * @return true if deployment succeeded.
     */
    bool deployEnemyFleetRandomly(unsigned int seed);

    /**
     * @brief Resolves a player's shot against the enemy board.
     * @param row Target row index.
     * @param col Target column index.
     * @return Outcome of the shot.
     */
    ShotResult playerShoot(int row, int col);

    /**
     * @brief Executes one turn for the bot AI against the player's board.
     * @return Outcome of the bot's shot.
     */
    ShotResult botTurn();

    bool isGameOver() const;
    const std::string& getWinner() const;
    std::string getAIName() const;

    Board& getPlayerBoard();
    Board& getEnemyBoard();

private:
    void notifyShot(const std::string& shooter, Coordinate target, ShotResult result);
    void notifyGameOver(const std::string& winner);

    Board playerBoard_;
    Board enemyBoard_;
    std::unique_ptr<AIStrategy> ai_;
    std::vector<IGameObserver*> observers_;
    bool gameOver_ = false;
    std::string winner_;
};