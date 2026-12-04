
#include "text_grid_file.hpp"

#include <fstream>
#include <vector>

bool TextGridFile::Load(
    const std::string& filename,
    Grid& grid
) const
{
    std::ifstream file(filename);

    if (!file.is_open())
        return false;

    int fileRows, fileColumns;

    if (!(file >> fileRows >> fileColumns))
        return false;

    if (fileRows <= 0 || fileColumns <= 0)
        return false;

    // Lecture dans une matrice temporaire
    std::vector<std::vector<int>> values(
        fileRows,
        std::vector<int>(fileColumns)
    );

    for (int row = 0; row < fileRows; row++)
    {
        for (int column = 0; column < fileColumns; column++)
        {
            int value;

            if (!(file >> value) || (value != 0 && value != 1))
                return false;

            values[row][column] = value;
        }
    }

    // Redimensionnement et remplissage de la grille
    grid.Resize(fileRows, fileColumns);

    for (int row = 0; row < fileRows; row++)
    {
        for (int column = 0; column < fileColumns; column++)
        {
            grid.SetValue(row, column, values[row][column]);
        }
    }

    return true;
}
