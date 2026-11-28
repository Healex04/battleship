#include "Board.hpp"
#include <random>
#include <algorithm>

Board::Board(int size)
    : size_(size),
      grid_(size, std::vector<CellState>(size, CellState::Empty)),
      shipIndexGrid_(size, std::vector<int>(size, -1)) {}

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

        if (!isInside(r, c)) {
            return false;
        }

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

    int shipIndex = static_cast<int>(ships_.size());
    int length = ship.getLength();

    for (int i = 0; i < length; ++i) {
        int r = (orientation == Orientation::Vertical) ? row + i : row;
        int c = (orientation == Orientation::Horizontal) ? col + i : col;
        grid_[r][c] = CellState::Ship;
        shipIndexGrid_[r][c] = shipIndex;
    }

    ships_.push_back(ship);
    return true;
}

bool Board::placeFleetRandomly(const std::vector<Ship>& fleet, unsigned int seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> posDist(0, size_ - 1);
    std::uniform_int_distribution<int> dirDist(0, 1);

    for (const auto& ship : fleet) {
        bool placed = false;
        for (int attempt = 0; attempt < 1000 && !placed; ++attempt) {
            int row = posDist(rng);
            int col = posDist(rng);
            Orientation dir = (dirDist(rng) == 0) ? Orientation::Horizontal : Orientation::Vertical;
            placed = placeShip(ship, row, col, dir);
        }
        if (!placed) {
            return false;
        }
    }
    return true;
}

ShotResult Board::shoot(int row, int col) {
    if (!isInside(row, col)) {
        return ShotResult::Invalid;
    }

    CellState current = grid_[row][col];
    if (current == CellState::Hit || current == CellState::Miss) {
        return ShotResult::AlreadyShot;
    }

    if (current == CellState::Empty) {
        grid_[row][col] = CellState::Miss;
        return ShotResult::Miss;
    }

    grid_[row][col] = CellState::Hit;
    int shipIdx = shipIndexGrid_[row][col];
    ships_[shipIdx].hit();

    return ships_[shipIdx].isSunk() ? ShotResult::Sunk : ShotResult::Hit;
}

bool Board::allShipsSunk() const {
    if (ships_.empty()) {
        return false;
    }
    return std::all_of(ships_.begin(), ships_.end(), [](const Ship& ship) {
        return ship.isSunk();
    });
}