#pragma once

/**
 * @brief A torpedó játék tábláját kezelő osztály.
 */
class Board {
public:
    /**
     * @brief Létrehoz egy megadott méretű játéktáblát.
     * @param size A tábla oldalhossza (alapértelmezetten 10x10).
     */
    explicit Board(int size = 10);

    /**
     * @brief Visszaadja a tábla méretét.
     * @return A tábla oldalhossza.
     */
    int getSize() const;

private:
    int size_;
};