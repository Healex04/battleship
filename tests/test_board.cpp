#include <gtest/gtest.h>
#include "Board.hpp"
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

    // Külön, nem érintkező helyre függőlegesen
    EXPECT_TRUE(board.placeShip(destroyer, 5, 5, Orientation::Vertical));
    EXPECT_EQ(board.getCell(5, 5), CellState::Ship);
    EXPECT_EQ(board.getCell(6, 5), CellState::Ship);
}

TEST(BoardPlacementTest, RejectsOutOfBounds) {
    Board board(10);
    Ship battleship = ShipFactory::createShip(ShipType::Battleship); // hossz: 4

    EXPECT_FALSE(board.placeShip(battleship, 0, 7, Orientation::Horizontal)); // kilóg jobbra (7,8,9,10)
    EXPECT_FALSE(board.placeShip(battleship, 8, 0, Orientation::Vertical));   // kilóg lefelé
    EXPECT_FALSE(board.placeShip(battleship, -1, 0, Orientation::Horizontal));
}

TEST(BoardPlacementTest, RejectsOverlappingShips) {
    Board board(10);
    Ship cruiser = ShipFactory::createShip(ShipType::Cruiser);

    EXPECT_TRUE(board.placeShip(cruiser, 2, 2, Orientation::Horizontal)); // (2,2), (2,3), (2,4)
    EXPECT_FALSE(board.placeShip(cruiser, 1, 3, Orientation::Vertical));  // keresztezné a (2,3)-nál
}

TEST(BoardPlacementTest, RejectsTouchingShips) {
    Board board(10);
    Ship destroyer = ShipFactory::createShip(ShipType::Destroyer);

    EXPECT_TRUE(board.placeShip(destroyer, 4, 4, Orientation::Horizontal)); // (4,4), (4,5)

    // Közvetlenül alatta (oldalsó érintkezés)
    EXPECT_FALSE(board.placeShip(destroyer, 5, 4, Orientation::Horizontal));
    // Közvetlenül mellette jobbra
    EXPECT_FALSE(board.placeShip(destroyer, 4, 6, Orientation::Horizontal));
    // Átlósan érintkezve a (3,3) mezőn keresztül
    EXPECT_FALSE(board.placeShip(destroyer, 2, 3, Orientation::Vertical));
}