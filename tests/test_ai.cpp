#include <algorithm>
#include <memory>
#include <vector>
#include <gtest/gtest.h>
#include "AIStrategy.hpp"
#include "Board.hpp"
#include "Ship.hpp"

TEST(CombatTest, ShootHandlesMissHitSunkAndDuplicates) {
    Board board(10);
    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer); // length 2
    ASSERT_TRUE(board.placeShip(destroyer, 0, 0, Orientation::Horizontal));

    EXPECT_EQ(board.shoot(5, 5), ShotResult::Miss);
    EXPECT_EQ(board.shoot(5, 5), ShotResult::AlreadyShot);
    EXPECT_EQ(board.shoot(-1, 0), ShotResult::Invalid);

    EXPECT_EQ(board.shoot(0, 0), ShotResult::Hit);
    EXPECT_FALSE(board.allShipsSunk());

    EXPECT_EQ(board.shoot(0, 1), ShotResult::Sunk);
    EXPECT_TRUE(board.allShipsSunk());
}

TEST(CombatTest, RandomFleetPlacementDeploysAllShips) {
    Board board(10);
    auto fleet = ShipFactory::createStandardFleet();
    ASSERT_TRUE(board.placeFleetRandomly(fleet, 12345));

    // Total ship cells: 5 + 4 + 3 + 3 + 2 = 17
    int shipCells = 0;
    for (int r = 0; r < 10; ++r) {
        for (int c = 0; c < 10; ++c) {
            if (board.getCell(r, c) == CellState::Ship) {
                ++shipCells;
            }
        }
    }
    EXPECT_EQ(shipCells, 17);
}

TEST(AIStrategyTest, RandomAISelectsValidUnshotCell) {
    Board board(10);
    std::unique_ptr<AIStrategy> ai = std::make_unique<RandomAI>(42);

    Coordinate target = ai->chooseTarget(board);
    EXPECT_GE(target.row, 0);
    EXPECT_LT(target.row, 10);
    EXPECT_GE(target.col, 0);
    EXPECT_LT(target.col, 10);
}

TEST(AIStrategyTest, HuntAndTargetTargetsNeighborsAfterHit) {
    Board board(10);
    std::unique_ptr<AIStrategy> ai = std::make_unique<HuntAndTargetAI>(42);

    // Simulate a hit at (5, 5)
    board.shoot(5, 5);
    ai->notifyShotResult({5, 5}, ShotResult::Hit);

    Coordinate next = ai->chooseTarget(board);
    std::vector<Coordinate> expectedNeighbors = {
        {4, 5}, {6, 5}, {5, 4}, {5, 6}
    };

    bool isNeighbor = std::find(expectedNeighbors.begin(), expectedNeighbors.end(), next)
                      != expectedNeighbors.end();
    EXPECT_TRUE(isNeighbor);
}