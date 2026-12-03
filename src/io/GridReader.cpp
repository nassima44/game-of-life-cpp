#include "io/GridReader.hpp"

#include <fstream>
#include <stdexcept>

Grid GridReader::read(const std::string& path) const
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("impossible d'ouvrir le fichier \"" + path + "\"");
    }
    return read(file);
}

Grid GridReader::read(std::istream& input) const
{
    int rows = 0;
    int cols = 0;
    if (!(input >> rows >> cols))
    {
        throw std::runtime_error("première ligne invalide : on attend \"lignes colonnes\"");
    }
    if (rows <= 0 || cols <= 0)
    {
        throw std::runtime_error("la taille de la grille doit être strictement positive");
    }

    Grid grid(rows, cols);
    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < cols; ++col)
        {
            int value = 0;
            if (!(input >> value))
            {
                throw std::runtime_error("valeur manquante ou illisible à la ligne "
                                         + std::to_string(row + 2) + " du fichier");
            }
            if (value != 0 && value != 1)
            {
                throw std::runtime_error("valeur " + std::to_string(value) + " à la ligne "
                                         + std::to_string(row + 2)
                                         + " : seuls 0 et 1 sont acceptés");
            }
            grid.cellAt(row, col).setAlive(value == 1);
        }
    }

    std::string extra;
    if (input >> extra)
    {
        throw std::runtime_error("le fichier contient plus de valeurs que la taille annoncée");
    }
    return grid;
}
