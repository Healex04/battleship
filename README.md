# Battleship (C++ Console Game)

A modular console-based Battleship game implemented in C++17, built to demonstrate production software engineering practices: modern CMake, GoF & architectural design patterns, automated unit testing with GoogleTest/CTest, GitHub Actions CI, and Doxygen API documentation.

## Features

- Standard 10x10 Battleship rules (5-ship fleet, no overlapping or touching ships — including diagonally).
- Side-by-side console visualization with fog-of-war on the enemy board.
- Manual or random fleet deployment.
- Two selectable AI opponents: **Random AI (Easy)** and **Hunt & Target AI (Hard)**.
- Real-time combat logging and end-of-match accuracy statistics.

## Architecture & Design Patterns

- **Factory Method (`ShipFactory`)**: Centralizes creation of individual ship types and the standard 5-ship fleet without unnecessary subclasses (*Composition over Inheritance*).
- **Strategy (`AIStrategy`, `RandomAI`, `HuntAndTargetAI`)**: Encapsulates bot targeting algorithms behind a polymorphic interface so difficulty can be swapped at runtime.
- **Observer (`IGameObserver`, `ConsoleEventLogger`, `StatsTracker`)**: Decouples game logic (`Game`) from event logging and match statistics tracking.
- **MVC Separation**:
  - *Model*: `Board`, `Ship`
  - *View*: `ConsoleView`
  - *Controller*: `Game`

## Project Structure

```text
battleship/
├── .github/workflows/ci.yml  # GitHub Actions CI pipeline
├── CMakeLists.txt            # Build, test, and documentation configuration
├── Doxyfile                  # Doxygen configuration
├── include/                  # Public headers with Doxygen comments
├── src/                      # Implementation files and main entry point
└── tests/                    # GoogleTest unit test suites
```

## Prerequisites

- C++17 compatible compiler (`g++` or `clang++`)
- CMake 3.15+
- Internet connection on first configure (for automatic GoogleTest download via `FetchContent`)
- Doxygen *(optional, for generating HTML documentation)*

## Build & Run

```bash
cmake -B build
cmake --build build
./build/battleship
```

## Running Automated Tests

All unit tests are integrated with CTest and automatically executed on every push via GitHub Actions:

```bash
ctest --test-dir build --output-on-failure
```

## Generating Documentation (Doxygen)

```bash
cmake -B build -DBUILD_DOC=ON
cmake --build build --target doc
```

Open `docs/html/index.html` in your browser to view the generated API documentation.


## Usage Example

```text
========================================
             BATTLESHIP
========================================

Select opponent difficulty:
  1) Easy   - Random AI
  2) Hard   - Hunt & Target AI
Choice (1 or 2): 2

How would you like to deploy your fleet?
  1) Manual placement
  2) Random placement
Choice (1 or 2): 2
>> Your fleet has been randomly deployed!

Battle begins against Hunt & Target AI (Hard)!

      PLAYER BOARD                    ENEMY BOARD
   1 2 3 4 5 6 7 8 9 10           1 2 3 4 5 6 7 8 9 10
A  . . . . . # # # # .         A  . . . . . . . . . . 
B  . . . . . . . . . .         B  . . . . . . . . . . 
C  . . . . . . . . . .         C  . . . . . . . . . . 
D  . # # # . . # . . .         D  . . . . . . . . . . 
E  . . . . . . # . . .         E  . . . . . . . . . . 
F  . . . . # . # . . .         F  . . . . . . . . . . 
G  . . . . # . . . . .         G  . . . . . . . . . . 
H  . . . . # . . . . .         H  . . . . . . . . . . 
I  . . . . # . . . . #         I  . . . . . . . . . . 
J  . . . . # . . . . #         J  . . . . . . . . . . 

Legend: [.] Water / Unknown   [#] Your ship   [X] Hit   [o] Miss

Enter target coordinate to fire (e.g., B4): D3
[LOG] Player fired at D3: MISS.
[LOG] Bot fired at C10: MISS.

      PLAYER BOARD                    ENEMY BOARD
   1 2 3 4 5 6 7 8 9 10           1 2 3 4 5 6 7 8 9 10
A  . . . . . # # # # .         A  . . . . . . . . . . 
B  . . . . . . . . . .         B  . . . . . . . . . . 
C  . . . . . . . . . o         C  . . . . . . . . . . 
D  . # # # . . # . . .         D  . . o . . . . . . . 
E  . . . . . . # . . .         E  . . . . . . . . . . 
F  . . . . # . # . . .         F  . . . . . . . . . . 
G  . . . . # . . . . .         G  . . . . . . . . . . 
H  . . . . # . . . . .         H  . . . . . . . . . . 
I  . . . . # . . . . #         I  . . . . . . . . . . 
J  . . . . # . . . . #         J  . . . . . . . . . . 

Legend: [.] Water / Unknown   [#] Your ship   [X] Hit   [o] Miss
```

## Code Quality & Analysis

Static analysis and dynamic memory checking are integrated into the GitHub Actions CI pipeline and can also be run locally:

```bash
cppcheck --enable=warning,style,performance,portability --suppress=missingIncludeSystem --error-exitcode=1 -I include src/
valgrind --leak-check=full --error-exitcode=1 ./build/battleship_tests
```