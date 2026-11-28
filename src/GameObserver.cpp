#include "GameObserver.hpp"
#include <iomanip>

ConsoleEventLogger::ConsoleEventLogger(std::ostream& out) : out_(out) {}

std::string ConsoleEventLogger::formatCoordinate(Coordinate coord) {
    char rowLabel = static_cast<char>('A' + coord.row);
    return std::string(1, rowLabel) + std::to_string(coord.col + 1);
}

void ConsoleEventLogger::onShotFired(const std::string& shooter, Coordinate target, ShotResult result) {
    out_ << "[LOG] " << shooter << " fired at " << formatCoordinate(target) << ": ";
    switch (result) {
        case ShotResult::Miss: out_ << "MISS.\n"; break;
        case ShotResult::Hit:  out_ << "HIT!\n"; break;
        case ShotResult::Sunk: out_ << "HIT AND SUNK!\n"; break;
        default:               out_ << "INVALID.\n"; break;
    }
}

void ConsoleEventLogger::onGameOver(const std::string& winner) {
    out_ << "\n========================================\n";
    out_ << "  GAME OVER! Winner: " << winner << "\n";
    out_ << "========================================\n";
}

void StatsTracker::onShotFired(const std::string& shooter, Coordinate target, ShotResult result) {
    (void)target;
    if (result != ShotResult::Miss && result != ShotResult::Hit && result != ShotResult::Sunk) {
        return;
    }

    bool isHit = (result == ShotResult::Hit || result == ShotResult::Sunk);
    if (shooter == "Player") {
        playerShots_++;
        if (isHit) playerHits_++;
    } else {
        botShots_++;
        if (isHit) botHits_++;
    }
}

void StatsTracker::onGameOver(const std::string& winner) {
    winner_ = winner;
}

int StatsTracker::getPlayerShots() const { return playerShots_; }
int StatsTracker::getPlayerHits() const { return playerHits_; }

double StatsTracker::getPlayerAccuracy() const {
    return (playerShots_ == 0) ? 0.0 : (100.0 * playerHits_ / playerShots_);
}

int StatsTracker::getBotShots() const { return botShots_; }
int StatsTracker::getBotHits() const { return botHits_; }

double StatsTracker::getBotAccuracy() const {
    return (botShots_ == 0) ? 0.0 : (100.0 * botHits_ / botShots_);
}

const std::string& StatsTracker::getWinner() const { return winner_; }

void StatsTracker::printSummary(std::ostream& out) const {
    out << "\n--- MATCH STATISTICS ---\n"
        << std::fixed << std::setprecision(1)
        << "Player: " << playerHits_ << "/" << playerShots_
        << " hits (" << getPlayerAccuracy() << "% accuracy)\n"
        << "Bot:    " << botHits_ << "/" << botShots_
        << " hits (" << getBotAccuracy() << "% accuracy)\n";
}