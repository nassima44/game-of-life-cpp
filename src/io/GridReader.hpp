#pragma once

#include <istream>
#include <string>

#include "core/Grid.hpp"

// Lit une grille au format :
//   première ligne : nombre_de_lignes nombre_de_colonnes
//   puis la matrice de 0 (morte) et 1 (vivante)
// Lance une exception (std::runtime_error) si le contenu est invalide.
class GridReader
{
public:
    Grid read(const std::string& path) const;  // depuis un fichier
    Grid read(std::istream& input) const;      // depuis n'importe quel flux (utile pour les tests)
};
