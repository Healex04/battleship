#pragma once
#include <vector>
#include "Ship.hpp"

/**
 * @brief Possible states of a single cell on the game board.
 */
enum class CellState {
    Empty, ///< Unoccupied water
    Ship,  ///< Occupied by an undamaged ship segment
    Hit,   ///< Ship segment that has been hit
    Miss   ///< Shot fired into empty water
};

/**
 * @brief Outcome of firing a shot at a board coordinate.
 */
enum class ShotResult {
    Invalid,     ///< Coordinates are outside the board
    AlreadyShot, ///< Cell was already targeted earlier
    Miss,        ///< Shot landed in empty water
    Hit,         ///< Shot hit a ship, but it is still afloat
    Sunk         ///< Shot hit and sank a ship
};

/**
 * @brief Manages the 2D game grid, ship placement rules, and combat resolution.
 */
class Board {
public:
    /**
     * @brief Constructs an empty square game board.
     * @param size Side length of the board (defaults to 10x10).
     */
    explicit Board(int size = 10);

    int getSize() const;

    /**
     * @brief Retrieves the state of a specific cell.
     * @param row Zero-based row index.
     * @param col Zero-based column index.
     * @return Current state of the cell (Empty if out of bounds).
     */
    CellState getCell(int row, int col) const;

    /**
     * @brief Validates whether a ship can be placed at the given coordinates.
     *        Ensures the ship stays within bounds and does not overlap or touch
     *        (even diagonally) any existing ship.
     * @param ship The ship to validate.
     * @param row Starting row index.
     * @param col Starting column index.
     * @param orientation Horizontal or Vertical placement.
     * @return true if placement is valid, false otherwise.
     */
    bool canPlaceShip(const Ship& ship, int row, int col, Orientation orientation) const;

    /**
     * @brief Places a ship onto the board if the position is valid.
     * @param ship The ship to place.
     * @param row Starting row index.
     * @param col Starting column index.
     * @param orientation Horizontal or Vertical placement.
     * @return true if the ship was placed successfully, false otherwise.
     */
    bool placeShip(const Ship& ship, int row, int col, Orientation orientation);

    /**
     * @brief Randomly deploys an entire fleet onto the board using a deterministic seed.
     * @param fleet List of ships to place.
     * @param seed Random number generator seed.
     * @return true if all ships were successfully placed, false otherwise.
     */
    bool placeFleetRandomly(const std::vector<Ship>& fleet, unsigned int seed);

    /**
     * @brief Fires a shot at the specified cell and updates board and ship state.
     * @param row Target row index.
     * @param col Target column index.
     * @return Result of the shot (Miss, Hit, Sunk, AlreadyShot, or Invalid).
     */
    ShotResult shoot(int row, int col);

    /**
     * @brief Checks whether every deployed ship on the board has been sunk.
     * @return true if all ships are sunk, false otherwise.
     */
    bool allShipsSunk() const;

private:
    bool isInside(int row, int col) const;

    int size_;
    std::vector<std::vector<CellState>> grid_;
    std::vector<std::vector<int>> shipIndexGrid_;
    std::vector<Ship> ships_;
};