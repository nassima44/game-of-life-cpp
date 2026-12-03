#include "core/Grid.hpp"

#include <stdexcept>
#include <string>

Grid::Grid(int rowCount, int colCount)
    : rows(rowCount),
      cols(colCount)
{
    if (rows <= 0 || cols <= 0)
    {
        throw std::invalid_argument("la grille doit avoir au moins 1 ligne et 1 colonne");
    }
    cells.resize(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols));
}

int Grid::getRows() const
{
    return rows;
}

int Grid::getCols() const
{
    return cols;
}

Cell& Grid::cellAt(int row, int col)
{
    return cells[index(row, col)];
}

const Cell& Grid::cellAt(int row, int col) const
{
    return cells[index(row, col)];
}

int Grid::countAliveNeighbours(int row, int col) const
{
    int count = 0;
    for (int dRow = -1; dRow <= 1; ++dRow)
    {
        for (int dCol = -1; dCol <= 1; ++dCol)
        {
            if (dRow == 0 && dCol == 0)
            {
                continue; // la cellule elle-même n'est pas sa propre voisine
            }
            int r = row + dRow;
            int c = col + dCol;
            if (r < 0 || r >= rows || c < 0 || c >= cols)
            {
                continue; // en dehors de la grille : pas de voisine
            }
            if (cells[index(r, c)].isAlive())
            {
                ++count;
            }
        }
    }
    return count;
}

bool Grid::operator==(const Grid& other) const
{
    if (rows != other.rows || cols != other.cols)
    {
        return false;
    }
    for (std::size_t i = 0; i < cells.size(); ++i)
    {
        if (cells[i].isAlive() != other.cells[i].isAlive())
        {
            return false;
        }
    }
    return true;
}

bool Grid::operator!=(const Grid& other) const
{
    return !(*this == other);
}

int Grid::index(int row, int col) const
{
    if (row < 0 || row >= rows || col < 0 || col >= cols)
    {
        throw std::out_of_range("case (" + std::to_string(row) + ", " + std::to_string(col)
                                + ") en dehors de la grille");
    }
    // La case (row, col) d'un tableau rangé ligne par ligne est à la position row * cols + col.
    return row * cols + col;
}
