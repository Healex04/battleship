#include "Board.hpp"

Board::Board(int size) : size_(size) {}

int Board::getSize() const {
    return size_;
}