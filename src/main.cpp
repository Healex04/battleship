#include <iostream>
#include "Board.hpp"

int main() {
    Board board(10);
    std::cout << "Torpedo jatek inicializalva! Tabla merete: "
              << board.getSize() << "x" << board.getSize() << "\n";
    return 0;
}