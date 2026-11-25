#include "Board.hpp"

Board::Board(int size)
    : size_(size), grid_(size, std::vector<CellState>(size, CellState::Empty)) {}

int Board::getSize() const {
    return size_;
}

bool Board::isInside(int row, int col) const {
    return row >= 0 && row < size_ && col >= 0 && col < size_;
}

CellState Board::getCell(int row, int col) const {
    if (!isInside(row, col)) {
        return CellState::Empty;
    }
    return grid_[row][col];
}

bool Board::canPlaceShip(const Ship& ship, int row, int col, Orientation orientation) const {
    int length = ship.getLength();

    for (int i = 0; i < length; ++i) {
        int r = (orientation == Orientation::Vertical) ? row + i : row;
        int c = (orientation == Orientation::Horizontal) ? col + i : col;

        // 1. Check board boundaries
        if (!isInside(r, c)) {
            return false;
        }

        // 2. Check 3x3 neighborhood (including diagonals) for adjacent ships
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                int nr = r + dr;
                int nc = c + dc;
                if (isInside(nr, nc) && grid_[nr][nc] == CellState::Ship) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool Board::placeShip(const Ship& ship, int row, int col, Orientation orientation) {
    if (!canPlaceShip(ship, row, col, orientation)) {
        return false;
    }

    int length = ship.getLength();
    for (int i = 0; i < length; ++i) {
        int r = (orientation == Orientation::Vertical) ? row + i : row;
        int c = (orientation == Orientation::Horizontal) ? col + i : col;
        grid_[r][c] = CellState::Ship;
    }

    ships_.push_back(ship);
    return true;
}