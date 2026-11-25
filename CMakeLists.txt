cmake_minimum_required(VERSION 3.15)
project(Battleship VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. A játéklogika külön könyvtárként (hogy a main és a tesztek is linkelhessenek rá)
add_library(BattleshipCore
    src/Board.cpp
    src/Ship.cpp
    src/ConsoleView.cpp
    src/AIStrategy.cpp
    src/GameObserver.cpp
    src/Game.cpp
)
target_include_directories(BattleshipCore PUBLIC ${PROJECT_SOURCE_DIR}/include)

# 2. A fő futtatható program
add_executable(battleship src/main.cpp)
target_link_libraries(battleship PRIVATE BattleshipCore)

# 3. Third-party könyvtár (GoogleTest) automatikus letöltése
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# 4. Automatikus tesztek (CTest) bekapcsolása
enable_testing()

add_executable(battleship_tests tests/test_board.cpp tests/test_ai.cpp tests/test_game.cpp)
target_link_libraries(battleship_tests PRIVATE BattleshipCore GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(battleship_tests)

# 5. Optional Doxygen documentation target
option(BUILD_DOC "Build API documentation with Doxygen" OFF)
if(BUILD_DOC)
    find_package(Doxygen)
    if(DOXYGEN_FOUND)
        add_custom_target(doc
            COMMAND ${DOXYGEN_EXECUTABLE} ${PROJECT_SOURCE_DIR}/Doxyfile
            WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM
        )
    else()
        message(WARNING "Doxygen was not found; 'doc' target will not be available.")
    endif()
endif()