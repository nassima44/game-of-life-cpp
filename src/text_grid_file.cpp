#include "text_grid_file.hpp"

#include <fstream>
#include <iostream>
#include <vector>

// Lecture du fichier de départ.
// On vérifie tout ce qui peut être faux pour que le programme ne plante jamais
// sur un mauvais fichier : dans ce cas on affiche la raison et on renvoie false.
bool TextGridFile::Load(const std::string& filename, Grid& grid) const
{
    // 1. ouverture du fichier
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << filename << std::endl;
        return false;
    }

    // 2. lecture de la taille (première ligne)
    int fileRows, fileColumns;

    if (!(file >> fileRows >> fileColumns) || fileRows <= 0 || fileColumns <= 0)
    {
        std::cerr << "Erreur : la première ligne doit contenir deux nombres positifs" << std::endl;
        return false;
    }

    // 3. lecture des valeurs, une par une.
    // On les range d'abord dans une matrice temporaire : la grille n'est modifiée
    // que si tout le fichier est correct.
    std::vector<std::vector<int>> values(
        fileRows,
        std::vector<int>(fileColumns)
    );

    for (int row = 0; row < fileRows; row++)
    {
        for (int column = 0; column < fileColumns; column++)
        {
            int value;

            // file >> value échoue s'il n'y a plus de valeur à lire,
            // et on refuse aussi tout ce qui n'est pas 0 ou 1
            if (!(file >> value) || (value != 0 && value != 1))
            {
                // row + 2 car la première ligne du fichier est celle de la taille
                std::cerr << "Erreur : valeur manquante ou différente de 0 et 1 à la ligne "
                          << row + 2 << std::endl;
                return false;
            }

            values[row][column] = value;
        }
    }

    // 4. il ne doit rien rester après la grille
    int extra;
    if (file >> extra)
    {
        std::cerr << "Erreur : le fichier contient trop de valeurs" << std::endl;
        return false;
    }

    // tout est bon : on donne sa taille à la grille et on la remplit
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

// Écriture d'une grille, au même format que le fichier de départ.
bool TextGridFile::Save(const std::string& filename, const Grid& grid) const
{
    std::ofstream file(filename);

    if (!file.is_open())
        return false;

    // la taille sur la première ligne
    file << grid.GetRows() << " " << grid.GetColumns() << "\n";

    // puis chaque ligne de la grille, valeurs séparées par un espace
    for (int row = 0; row < grid.GetRows(); row++)
    {
        for (int column = 0; column < grid.GetColumns(); column++)
        {
            if (column > 0)
                file << " ";

            file << grid.GetValue(row, column);
        }
        file << "\n";
    }

    return true;
}
