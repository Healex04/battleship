#pragma once
#include <iostream>
#include <string>
#include "Board.hpp"

/**
 * @brief Handles console rendering and user coordinate parsing (MVC View).
 */
class ConsoleView {
public:
    /**
     * @brief Renders the player and enemy boards side by side.
     * @param playerBoard The player's own board (ships visible).
     * @param enemyBoard The opponent's board (undamaged ships hidden).
     * @param out Output stream (defaults to std::cout).
     */
    static void renderBoards(const Board& playerBoard,
                             const Board& enemyBoard,
                             std::ostream& out = std::cout);

    /**
     * @brief Parses a board coordinate string (e.g., "B4") into zero-based indices.
     * @param input User-provided coordinate string.
     * @param row Output row index (0..9).
     * @param col Output column index (0..9).
     * @return true if the input format is valid, false otherwise.
     */
    static bool parseCoordinate(const std::string& input, int& row, int& col);

private:
    static char cellToChar(CellState state, bool hideShips);
};