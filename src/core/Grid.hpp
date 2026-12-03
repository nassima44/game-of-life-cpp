#pragma once

#include <vector>

#include "core/Cell.hpp"

// Grille rectangulaire de cellules.
// Les bords ne se rejoignent pas : une cellule au bord a simplement moins de voisines.
class Grid
{
public:
    Grid(int rowCount, int colCount);

    int getRows() const;
    int getCols() const;

    Cell& cellAt(int row, int col);
    const Cell& cellAt(int row, int col) const;

    int countAliveNeighbours(int row, int col) const;

    // Deux grilles sont égales si elles ont la même taille et les mêmes états.
    bool operator==(const Grid& other) const;
    bool operator!=(const Grid& other) const;

private:
    int index(int row, int col) const;

    int rows;
    int cols;
    std::vector<Cell> cells; // les cellules rangées ligne par ligne
};
