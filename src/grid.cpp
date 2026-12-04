#include "grid.hpp"

// on part d'une grille vide, puis Resize() lui donne sa vraie taille
Grid::Grid(int newRows, int newColumns)
    : rows(0),
      columns(0)
{
    Resize(newRows, newColumns);
}

void Grid::Resize(int newRows, int newColumns)
{
    // une taille nulle ou négative n'a pas de sens : on ne change rien
    if (newRows <= 0 || newColumns <= 0)
        return;

    rows = newRows;
    columns = newColumns;

    // on crée "rows" lignes de "columns" cellules.
    // Le constructeur de Cell crée des cellules mortes par défaut.
    cells = std::vector<std::vector<Cell>>(
        rows,
        std::vector<Cell>(columns)
    );
}

int Grid::GetRows() const
{
    return rows;
}

int Grid::GetColumns() const
{
    return columns;
}

void Grid::SetValue(int row, int column, int value)
{
    // on vérifie que la case existe bien avant d'y toucher
    if (row >= 0 && row < rows &&
        column >= 0 && column < columns)
    {
        // la grille ne modifie pas l'état elle-même : elle le demande à la cellule
        cells[row][column].SetAlive(value == 1);
    }
}

int Grid::GetValue(int row, int column) const
{
    if (row >= 0 && row < rows &&
        column >= 0 && column < columns)
    {
        return cells[row][column].IsAlive() ? 1 : 0;
    }

    // En dehors de la grille, on renvoie 0 comme pour une cellule morte.
    // C'est ce qui fait que les bords ne se rejoignent pas quand on compte les voisines.
    return 0;
}

bool Grid::Equals(const Grid& other) const
{
    // deux grilles de tailles différentes ne peuvent pas être égales
    if (rows != other.rows || columns != other.columns)
        return false;

    // on compare les cellules une par une, au premier écart on s'arrête
    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            if (GetValue(row, column) != other.GetValue(row, column))
                return false;
        }
    }

    return true;
}
