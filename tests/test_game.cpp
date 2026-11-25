#include <memory>
#include <sstream>
#include <gtest/gtest.h>
#include "AIStrategy.hpp"
#include "Game.hpp"
#include "GameObserver.hpp"
#include "Ship.hpp"

TEST(GameObserverTest, StatsTrackerRecordsAccuracyAndWinner) {
    Game game(std::make_unique<RandomAI>(42), 10);
    StatsTracker stats;
    game.addObserver(&stats);

    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer);
    ASSERT_TRUE(game.getEnemyBoard().placeShip(destroyer, 0, 0, Orientation::Horizontal));

    EXPECT_EQ(game.playerShoot(5, 5), ShotResult::Miss);
    // Duplicate shot should not be counted
    EXPECT_EQ(game.playerShoot(5, 5), ShotResult::AlreadyShot);
    EXPECT_EQ(game.playerShoot(0, 0), ShotResult::Hit);
    EXPECT_EQ(game.playerShoot(0, 1), ShotResult::Sunk);

    EXPECT_TRUE(game.isGameOver());
    EXPECT_EQ(game.getWinner(), "Player");
    EXPECT_EQ(stats.getWinner(), "Player");
    EXPECT_EQ(stats.getPlayerShots(), 3);
    EXPECT_EQ(stats.getPlayerHits(), 2);
    EXPECT_NEAR(stats.getPlayerAccuracy(), 66.7, 0.1);
}

TEST(GameObserverTest, BotCanSinkPlayerFleetAndTriggerGameOver) {
    Game game(std::make_unique<HuntAndTargetAI>(99), 5);
    StatsTracker stats;
    game.addObserver(&stats);

    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer);
    ASSERT_TRUE(game.getPlayerBoard().placeShip(destroyer, 2, 2, Orientation::Horizontal));

    for (int turn = 0; turn < 25 && !game.isGameOver(); ++turn) {
        game.botTurn();
    }

    EXPECT_TRUE(game.isGameOver());
    EXPECT_EQ(game.getWinner(), "Bot");
    EXPECT_EQ(stats.getBotHits(), 2);
    EXPECT_GE(stats.getBotShots(), 2);
}

TEST(GameObserverTest, ConsoleEventLoggerFormatsEvents) {
    std::ostringstream oss;
    ConsoleEventLogger logger(oss);

    logger.onShotFired("Player", {1, 3}, ShotResult::Hit);
    logger.onGameOver("Player");

    std::string output = oss.str();
    EXPECT_NE(output.find("B4"), std::string::npos);
    EXPECT_NE(output.find("HIT!"), std::string::npos);
    EXPECT_NE(output.find("Winner: Player"), std::string::npos);
}