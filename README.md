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