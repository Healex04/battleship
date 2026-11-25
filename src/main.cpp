#include <cctype>
#include <iostream>
#include <string>
#include "Board.hpp"
#include "ConsoleView.hpp"
#include "Ship.hpp"

int main() {
    Board playerBoard(10);
    Board enemyBoard(10);
    auto fleet = ShipFactory::createStandardFleet();

    std::cout << "=== BATTLESHIP ===\n";
    std::cout << "Deploy your fleet! Ships cannot overlap or touch (including diagonally).\n";

    for (const auto& ship : fleet) {
        bool placed = false;
        while (!placed) {
            ConsoleView::renderBoards(playerBoard, enemyBoard);

            std::cout << "Next ship: " << ship.getName()
                      << " (length: " << ship.getLength() << ")\n";
            std::cout << "Enter start coordinate and orientation (e.g., B4 H or C2 V): ";

            std::string coordInput, dirInput;
            if (!(std::cin >> coordInput >> dirInput)) {
                return 0;
            }

            int row = -1;
            int col = -1;
            if (!ConsoleView::parseCoordinate(coordInput, row, col)) {
                std::cout << ">> Invalid coordinate! Use a letter A-J and a number 1-10 (e.g., B4).\n";
                continue;
            }

            char dirChar = static_cast<char>(std::toupper(static_cast<unsigned char>(dirInput[0])));
            Orientation orientation;
            if (dirInput.size() == 1 && dirChar == 'H') {
                orientation = Orientation::Horizontal;
            } else if (dirInput.size() == 1 && dirChar == 'V') {
                orientation = Orientation::Vertical;
            } else {
                std::cout << ">> Invalid orientation! Use 'H' (horizontal) or 'V' (vertical).\n";
                continue;
            }

            if (playerBoard.placeShip(ship, row, col, orientation)) {
                placed = true;
                std::cout << ">> " << ship.getName() << " deployed!\n";
            } else {
                std::cout << ">> Invalid position! The ship goes out of bounds or touches another ship.\n";
            }
        }
    }

    ConsoleView::renderBoards(playerBoard, enemyBoard);
    std::cout << "All ships deployed! Next step: shooting mechanics and bot AI.\n";

    return 0;
}