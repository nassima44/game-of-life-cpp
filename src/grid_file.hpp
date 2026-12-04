#pragma once

#include <string>

#include "grid.hpp"

// Un format de fichier de grille.
//
// GridFile est une classe abstraite : elle annonce qu'on peut lire (Load) et écrire
// (Save) une grille, sans dire comment. C'est la classe fille TextGridFile qui le fait
// pour le format texte de l'énoncé. Pour gérer un autre format, il suffirait
// d'ajouter une autre classe fille.
class GridFile
{
public:
    virtual ~GridFile() = default;

    // lit le fichier et remplit la grille, renvoie false si le fichier est incorrect
    virtual bool Load(const std::string& filename, Grid& grid) const = 0;

    // écrit la grille dans le fichier, renvoie false si l'écriture échoue
    virtual bool Save(const std::string& filename, const Grid& grid) const = 0;
};
