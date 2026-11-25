#include <cctype>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include "AIStrategy.hpp"
#include "ConsoleView.hpp"
#include "Game.hpp"
#include "GameObserver.hpp"
#include "Ship.hpp"

namespace {

std::unique_ptr<AIStrategy> selectAIStrategy() {
    while (true) {
        std::cout << "Select opponent difficulty:\n"
                  << "  1) Easy   - Random AI\n"
                  << "  2) Hard   - Hunt & Target AI\n"
                  << "Choice (1 or 2): ";
        std::string choice;
        if (!(std::cin >> choice)) {
            return nullptr;
        }
        if (choice == "1") return std::make_unique<RandomAI>();
        if (choice == "2") return std::make_unique<HuntAndTargetAI>();
        std::cout << ">> Invalid choice. Please enter 1 or 2.\n";
    }
}

bool deployPlayerFleetManually(Board& playerBoard, const Board& enemyBoard) {
    auto fleet = ShipFactory::createStandardFleet();
    std::cout << "\nDeploy your fleet! Ships cannot overlap or touch (including diagonally).\n";

    for (const auto& ship : fleet) {
        bool placed = false;
        while (!placed) {
            ConsoleView::renderBoards(playerBoard, enemyBoard);

            std::cout << "Next ship: " << ship.getName()
                      << " (length: " << ship.getLength() << ")\n"
                      << "Enter start coordinate and orientation (e.g., B4 H or C2 V): ";

            std::string coordInput, dirInput;
            if (!(std::cin >> coordInput >> dirInput)) {
                return false;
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
    return true;
}

} // namespace

int main() {
    std::cout << "========================================\n"
              << "             BATTLESHIP\n"
              << "========================================\n\n";

    auto ai = selectAIStrategy();
    if (!ai) {
        return 0;
    }

    Game game(std::move(ai), 10);
    ConsoleEventLogger logger(std::cout);
    StatsTracker stats;
    game.addObserver(&logger);
    game.addObserver(&stats);

    std::random_device rd;
    game.deployEnemyFleetRandomly(rd());

    while (true) {
        std::cout << "\nHow would you like to deploy your fleet?\n"
                  << "  1) Manual placement\n"
                  << "  2) Random placement\n"
                  << "Choice (1 or 2): ";
        std::string deployChoice;
        if (!(std::cin >> deployChoice)) {
            return 0;
        }
        if (deployChoice == "1") {
            if (!deployPlayerFleetManually(game.getPlayerBoard(), game.getEnemyBoard())) {
                return 0;
            }
            break;
        }
        if (deployChoice == "2") {
            game.deployPlayerFleetRandomly(rd());
            std::cout << ">> Your fleet has been randomly deployed!\n";
            break;
        }
        std::cout << ">> Invalid choice. Please enter 1 or 2.\n";
    }

    std::cout << "\nBattle begins against " << game.getAIName() << "!\n";

    while (!game.isGameOver()) {
        ConsoleView::renderBoards(game.getPlayerBoard(), game.getEnemyBoard());

        bool validShot = false;
        while (!validShot) {
            std::cout << "Enter target coordinate to fire (e.g., B4): ";
            std::string targetInput;
            if (!(std::cin >> targetInput)) {
                return 0;
            }

            int row = -1;
            int col = -1;
            if (!ConsoleView::parseCoordinate(targetInput, row, col)) {
                std::cout << ">> Invalid coordinate format! Use A-J and 1-10.\n";
                continue;
            }

            ShotResult result = game.playerShoot(row, col);
            if (result == ShotResult::Invalid) {
                std::cout << ">> Coordinate is out of bounds! Use A-J and 1-10.\n";
            } else if (result == ShotResult::AlreadyShot) {
                std::cout << ">> You already fired at that cell! Pick another target.\n";
            } else {
                validShot = true;
            }
        }

        if (!game.isGameOver()) {
            game.botTurn();
        }
    }

    ConsoleView::renderBoards(game.getPlayerBoard(), game.getEnemyBoard());
    stats.printSummary(std::cout);

    return 0;
}