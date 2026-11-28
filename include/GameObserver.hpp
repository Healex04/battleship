#pragma once
#include <iostream>
#include <string>
#include "AIStrategy.hpp"
#include "Board.hpp"

/**
 * @brief Observer interface for receiving game combat and lifecycle events (Observer Pattern).
 */
class IGameObserver {
public:
    virtual ~IGameObserver() = default;

    /**
     * @brief Called whenever a valid shot is resolved on either board.
     * @param shooter Name of the participant who fired ("Player" or "Bot").
     * @param target Target coordinate that was hit or missed.
     * @param result Outcome of the shot (Miss, Hit, or Sunk).
     */
    virtual void onShotFired(const std::string& shooter, Coordinate target, ShotResult result) = 0;

    /**
     * @brief Called when one side sinks all opposing ships.
     * @param winner Name of the winning side ("Player" or "Bot").
     */
    virtual void onGameOver(const std::string& winner) = 0;
};

/**
 * @brief Concrete observer that logs combat events to an output stream.
 */
class ConsoleEventLogger : public IGameObserver {
public:
    /**
     * @brief Constructs a logger writing to the given stream.
     * @param out Target output stream (defaults to std::cout).
     */
    explicit ConsoleEventLogger(std::ostream& out = std::cout);

    void onShotFired(const std::string& shooter, Coordinate target, ShotResult result) override;
    void onGameOver(const std::string& winner) override;

private:
    static std::string formatCoordinate(Coordinate coord);
    std::ostream& out_;
};

/**
 * @brief Concrete observer that collects shot counts and accuracy statistics.
 */
class StatsTracker : public IGameObserver {
public:
    void onShotFired(const std::string& shooter, Coordinate target, ShotResult result) override;
    void onGameOver(const std::string& winner) override;

    int getPlayerShots() const;
    int getPlayerHits() const;
    double getPlayerAccuracy() const;

    int getBotShots() const;
    int getBotHits() const;
    double getBotAccuracy() const;

    const std::string& getWinner() const;
    
    /**
     * @brief Prints a formatted summary of match statistics.
     * @param out Output stream (defaults to std::cout).
     */
    void printSummary(std::ostream& out = std::cout) const;

private:
    int playerShots_ = 0;
    int playerHits_ = 0;
    int botShots_ = 0;
    int botHits_ = 0;
    std::string winner_;
};