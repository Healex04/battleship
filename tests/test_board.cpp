#include <sstream>
#include <gtest/gtest.h>
#include "Board.hpp"
#include "ConsoleView.hpp"
#include "Ship.hpp"

TEST(BoardTest, DefaultSizeIsTen) {
    Board board;
    EXPECT_EQ(board.getSize(), 10);
}

TEST(ShipFactoryTest, CreatesStandardFleetOfFiveShips) {
    auto fleet = ShipFactory::createStandardFleet();
    EXPECT_EQ(fleet.size(), 5);
    EXPECT_EQ(fleet[0].getLength(), 5); // Carrier
    EXPECT_EQ(fleet[4].getLength(), 2); // Destroyer
}

TEST(BoardPlacementTest, ValidHorizontalAndVerticalPlacement) {
    Board board(10);
    Ship cruiser = ShipFactory::createShip(ShipType::Cruiser);
    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer);

    EXPECT_TRUE(board.placeShip(cruiser, 0, 0, Orientation::Horizontal));
    EXPECT_EQ(board.getCell(0, 0), CellState::Ship);
    EXPECT_EQ(board.getCell(0, 1), CellState::Ship);
    EXPECT_EQ(board.getCell(0, 2), CellState::Ship);

    EXPECT_TRUE(board.placeShip(destroyer, 5, 5, Orientation::Vertical));
    EXPECT_EQ(board.getCell(5, 5), CellState::Ship);
    EXPECT_EQ(board.getCell(6, 5), CellState::Ship);
}

TEST(BoardPlacementTest, RejectsOutOfBounds) {
    Board board(10);
    Ship battleship = ShipFactory::createShip(ShipType::Battleship); // length: 4

    EXPECT_FALSE(board.placeShip(battleship, 0, 7, Orientation::Horizontal));
    EXPECT_FALSE(board.placeShip(battleship, 8, 0, Orientation::Vertical));
    EXPECT_FALSE(board.placeShip(battleship, -1, 0, Orientation::Horizontal));
}

TEST(BoardPlacementTest, RejectsOverlappingShips) {
    Board board(10);
    Ship cruiser = ShipFactory::createShip(ShipType::Cruiser);

    EXPECT_TRUE(board.placeShip(cruiser, 2, 2, Orientation::Horizontal));
    EXPECT_FALSE(board.placeShip(cruiser, 1, 3, Orientation::Vertical));
}

TEST(BoardPlacementTest, RejectsTouchingShips) {
    Board board(10);
    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer);

    EXPECT_TRUE(board.placeShip(destroyer, 4, 4, Orientation::Horizontal));

    // Directly below (adjacent edge)
    EXPECT_FALSE(board.placeShip(destroyer, 5, 4, Orientation::Horizontal));
    // Directly to the right
    EXPECT_FALSE(board.placeShip(destroyer, 4, 6, Orientation::Horizontal));
    // Touching diagonally at (3,3)
    EXPECT_FALSE(board.placeShip(destroyer, 2, 3, Orientation::Vertical));
}

TEST(ConsoleViewTest, ParsesValidAndInvalidCoordinates) {
    int row = -1, col = -1;
    EXPECT_TRUE(ConsoleView::parseCoordinate("A1", row, col));
    EXPECT_EQ(row, 0);
    EXPECT_EQ(col, 0);

    EXPECT_TRUE(ConsoleView::parseCoordinate("j10", row, col));
    EXPECT_EQ(row, 9);
    EXPECT_EQ(col, 9);

    EXPECT_FALSE(ConsoleView::parseCoordinate("B4x", row, col));
    EXPECT_FALSE(ConsoleView::parseCoordinate("12", row, col));
    EXPECT_FALSE(ConsoleView::parseCoordinate("A0", row, col));
}

TEST(ConsoleViewTest, HidesEnemyShipsWhenRendering) {
    Board player(10);
    Board enemy(10);
    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer);

    player.placeShip(destroyer, 0, 0, Orientation::Horizontal);
    enemy.placeShip(destroyer, 0, 0, Orientation::Horizontal);

    std::ostringstream oss;
    ConsoleView::renderBoards(player, enemy, oss);
    std::string output = oss.str();

    // Only the player's 2 ship cells (#) should be visible; enemy ships remain hidden
    size_t hashCount = 0;
    for (char ch : output) {
        if (ch == '#') ++hashCount;
    }
    EXPECT_EQ(hashCount, 3);
}