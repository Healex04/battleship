#pragma once
#include <string>
#include <vector>

/**
 * @brief A hajó elhelyezésének iránya a táblán.
 */
enum class Orientation {
    Horizontal, ///< Vízszintes (balról jobbra)
    Vertical    ///< Függőleges (fentről lefelé)
};

/**
 * @brief A szabványos torpedó hajótípusok.
 */
enum class ShipType {
    Carrier,    ///< Repülőgép-hordozó (5 mező)
    Battleship, ///< Csatahajó (4 mező)
    Cruiser,    ///< Cirkáló (3 mező)
    Submarine,  ///< Tengeralattjáró (3 mező)
    Destroyer   ///< Romboló (2 mező)
};

/**
 * @brief Egyetlen hajót reprezentáló osztály.
 */
class Ship {
public:
    /**
     * @brief Létrehoz egy hajót névvel és hosszal.
     * @param name A hajó neve.
     * @param length A hajó hossza mezőkben.
     */
    Ship(std::string name, int length);

    std::string getName() const;
    int getLength() const;
    void hit();
    bool isSunk() const;

private:
    std::string name_;
    int length_;
    int hits_ = 0;
};

/**
 * @brief Factory osztály a hajók és a teljes flotta legyártásához.
 */
class ShipFactory {
public:
    /**
     * @brief Létrehoz egy adott típusú hajót.
     * @param type A kívánt hajótípus.
     * @return A legyártott Ship példány.
     */
    static Ship createShip(ShipType type);

    /**
     * @brief Létrehozza a szabványos 5 hajóból álló flottát.
     * @return A hajók listája.
     */
    static std::vector<Ship> createStandardFleet();
};