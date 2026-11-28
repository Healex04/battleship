#pragma once
#include <string>
#include <vector>

/**
 * @brief Orientation of a ship on the game board.
 */
enum class Orientation {
    Horizontal, ///< Placed left-to-right
    Vertical    ///< Placed top-to-bottom
};

/**
 * @brief Standard Battleship fleet types.
 */
enum class ShipType {
    Carrier,    ///< Aircraft Carrier (length 5)
    Battleship, ///< Battleship (length 4)
    Cruiser,    ///< Cruiser (length 3)
    Submarine,  ///< Submarine (length 3)
    Destroyer   ///< Destroyer (length 2)
};

/**
 * @brief Represents a single ship with a name, length, and hit counter.
 */
class Ship {
public:
    /**
     * @brief Constructs a new Ship object.
     * @param name Display name of the ship.
     * @param length Number of grid cells occupied by the ship.
     */
    Ship(std::string name, int length);

    const std::string& getName() const;
    int getLength() const;
    void hit();
    bool isSunk() const;

private:
    std::string name_;
    int length_;
    int hits_ = 0;
};

/**
 * @brief Factory class responsible for instantiating ships and standard fleets.
 */
class ShipFactory {
public:
    /**
     * @brief Creates a single ship of the specified type.
     * @param type The type of ship to create.
     * @return A configured Ship instance.
     */
    static Ship createShip(ShipType type);

    /**
     * @brief Creates the standard 5-ship Battleship fleet.
     * @return Vector containing all five standard ships.
     */
    static std::vector<Ship> createStandardFleet();
};