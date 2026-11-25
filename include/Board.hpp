#pragma once
#include <vector>
#include "Ship.hpp"

/**
 * @brief Egyetlen mező lehetséges állapotai a táblán.
 */
enum class CellState {
    Empty, ///< Üres víz
    Ship,  ///< Hajó van rajta
    Hit,   ///< Találat
    Miss   ///< Mellément lövés
};

/**
 * @brief A torpedó játék tábláját és a hajók elhelyezését kezelő osztály.
 */
class Board {
public:
    /**
     * @brief Létrehoz egy megadott méretű, üres játéktáblát.
     * @param size A tábla oldalhossza (alapértelmezetten 10x10).
     */
    explicit Board(int size = 10);

    int getSize() const;

    /**
     * @brief Lekérdezi egy adott mező állapotát.
     * @param row Sor index (0-tól size-1-ig).
     * @param col Oszlop index (0-tól size-1-ig).
     * @return A mező állapota.
     */
    CellState getCell(int row, int col) const;

    /**
     * @brief Ellenőrzi, hogy egy hajó szabályosan letehető-e az adott helyre.
     *        (Nem lóg ki, nem fed le másik hajót, és nem ér hozzá másik hajóhoz.)
     * @param ship A lehelyezendő hajó.
     * @param row Kezdő sor.
     * @param col Kezdő oszlop.
     * @param orientation Vízszintes vagy függőleges irány.
     * @return true, ha szabályos a lerakás, különben false.
     */
    bool canPlaceShip(const Ship& ship, int row, int col, Orientation orientation) const;

    /**
     * @brief Elhelyez egy hajót a táblán, ha a pozíció szabályos.
     * @return true, ha sikeres volt a lerakás, különben false.
     */
    bool placeShip(const Ship& ship, int row, int col, Orientation orientation);

private:
    bool isInside(int row, int col) const;

    int size_;
    std::vector<std::vector<CellState>> grid_;
    std::vector<Ship> ships_;
};