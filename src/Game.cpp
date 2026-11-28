#include "Game.hpp"
#include <utility>
#include "Ship.hpp"

Game::Game(std::unique_ptr<AIStrategy> ai, int boardSize)
    : playerBoard_(boardSize), enemyBoard_(boardSize), ai_(std::move(ai)) {}

void Game::addObserver(IGameObserver* observer) {
    if (observer != nullptr) {
        observers_.push_back(observer);
    }
}

bool Game::deployPlayerFleetRandomly(unsigned int seed) {
    return playerBoard_.placeFleetRandomly(ShipFactory::createStandardFleet(), seed);
}

bool Game::deployEnemyFleetRandomly(unsigned int seed) {
    return enemyBoard_.placeFleetRandomly(ShipFactory::createStandardFleet(), seed);
}

ShotResult Game::playerShoot(int row, int col) {
    if (gameOver_) {
        return ShotResult::Invalid;
    }

    ShotResult result = enemyBoard_.shoot(row, col);
    if (result == ShotResult::Miss || result == ShotResult::Hit || result == ShotResult::Sunk) {
        notifyShot("Player", {row, col}, result);
        if (enemyBoard_.allShipsSunk()) {
            gameOver_ = true;
            winner_ = "Player";
            notifyGameOver(winner_);
        }
    }
    return result;
}

ShotResult Game::botTurn() {
    if (gameOver_ || !ai_) {
        return ShotResult::Invalid;
    }

    Coordinate target = ai_->chooseTarget(playerBoard_);
    ShotResult result = playerBoard_.shoot(target.row, target.col);
    ai_->notifyShotResult(target, result);

    if (result == ShotResult::Miss || result == ShotResult::Hit || result == ShotResult::Sunk) {
        notifyShot("Bot", target, result);
        if (playerBoard_.allShipsSunk()) {
            gameOver_ = true;
            winner_ = "Bot";
            notifyGameOver(winner_);
        }
    }
    return result;
}

bool Game::isGameOver() const { return gameOver_; }
const std::string& Game::getWinner() const { return winner_; }
std::string Game::getAIName() const { return ai_ ? ai_->getName() : "None"; }

Board& Game::getPlayerBoard() { return playerBoard_; }
Board& Game::getEnemyBoard() { return enemyBoard_; }

void Game::notifyShot(const std::string& shooter, Coordinate target, ShotResult result) {
    for (IGameObserver* obs : observers_) {
        obs->onShotFired(shooter, target, result);
    }
}

void Game::notifyGameOver(const std::string& winner) {
    for (IGameObserver* obs : observers_) {
        obs->onGameOver(winner);
    }
}