#pragma once

#include <ostream>
#include <string>

#include "core/Grid.hpp"

// Écrit une grille au même format que le fichier d'entrée.
class GridWriter
{
public:
    void write(const Grid& grid, const std::string& path) const; // dans un fichier
    void write(const Grid& grid, std::ostream& output) const;    // dans n'importe quel flux (ex : std::cout)
};
