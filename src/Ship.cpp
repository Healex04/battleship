#include "Ship.hpp"
#include <utility>

Ship::Ship(std::string name, int length)
    : name_(std::move(name)), length_(length) {}

const std::string& Ship::getName() const { return name_; }
int Ship::getLength() const { return length_; }
void Ship::hit() { hits_++; }
bool Ship::isSunk() const { return hits_ >= length_; }

Ship ShipFactory::createShip(ShipType type) {
    switch (type) {
        case ShipType::Carrier:    return Ship("Carrier", 5);
        case ShipType::Battleship: return Ship("Battleship", 4);
        case ShipType::Cruiser:    return Ship("Cruiser", 3);
        case ShipType::Submarine:  return Ship("Submarine", 3);
        case ShipType::Destroyer:  return Ship("Destroyer", 2);
    }
    return Ship("Destroyer", 2);
}

std::vector<Ship> ShipFactory::createStandardFleet() {
    return {
        createShip(ShipType::Carrier),
        createShip(ShipType::Battleship),
        createShip(ShipType::Cruiser),
        createShip(ShipType::Submarine),
        createShip(ShipType::Destroyer)
    };
}