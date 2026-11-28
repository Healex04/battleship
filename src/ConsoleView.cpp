#include "ConsoleView.hpp"
#include <cctype>
#include <algorithm>

char ConsoleView::cellToChar(CellState state, bool hideShips) {
    switch (state) {
        case CellState::Empty: return '.';
        case CellState::Ship:  return hideShips ? '.' : '#';
        case CellState::Hit:   return 'X';
        case CellState::Miss:  return 'o';
    }
    return '.';
}

void ConsoleView::renderBoards(const Board& playerBoard,
                               const Board& enemyBoard,
                               std::ostream& out) {
    int size = playerBoard.getSize();

    out << "\n      PLAYER BOARD                    ENEMY BOARD\n";
    out << "   1 2 3 4 5 6 7 8 9 10           1 2 3 4 5 6 7 8 9 10\n";

    for (int r = 0; r < size; ++r) {
        char rowLabel = static_cast<char>('A' + r);

        // Left side: Player board (ships visible)
        out << rowLabel << "  ";
        for (int c = 0; c < size; ++c) {
            out << cellToChar(playerBoard.getCell(r, c), false) << ' ';
        }

        out << "        ";

        // Right side: Enemy board (ships hidden)
        out << rowLabel << "  ";
        for (int c = 0; c < size; ++c) {
            out << cellToChar(enemyBoard.getCell(r, c), true) << ' ';
        }

        out << '\n';
    }

    out << "\nLegend: [.] Water / Unknown   [#] Your ship   [X] Hit   [o] Miss\n\n";
}

bool ConsoleView::parseCoordinate(const std::string& input, int& row, int& col) {
    if (input.size() < 2 || input.size() > 3) {
        return false;
    }

    char rowChar = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));
    if (rowChar < 'A' || rowChar > 'Z') {
        return false;
    }

    if (std::any_of(input.begin() + 1, input.end(), [](char ch) {
            return !std::isdigit(static_cast<unsigned char>(ch));
        })) {
        return false;
    }

    int colNum = std::stoi(input.substr(1));
    if (colNum < 1) {
        return false;
    }

    row = rowChar - 'A';
    col = colNum - 1;
    return true;
}