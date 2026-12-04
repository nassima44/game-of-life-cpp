#pragma once

#include "grid_file.hpp"

// Fichier texte au format de l'énoncé :
//   - première ligne : nombre de lignes puis nombre de colonnes (ex : 5 10)
//   - puis la grille : 1 pour une cellule vivante, 0 pour une cellule morte
//
// Le même format sert pour lire le fichier de départ et pour écrire
// les itérations en mode console.
class TextGridFile : public GridFile
{
public:
    bool Load(const std::string& filename, Grid& grid) const override;
    bool Save(const std::string& filename, const Grid& grid) const override;
};
