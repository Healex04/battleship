#include <gtest/gtest.h>
#include "Board.hpp"

TEST(BoardTest, DefaultSizeIsTen) {
    Board board;
    EXPECT_EQ(board.getSize(), 10);
}

TEST(BoardTest, CustomSizeWorks) {
    Board board(8);
    EXPECT_EQ(board.getSize(), 8);
}