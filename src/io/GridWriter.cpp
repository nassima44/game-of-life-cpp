#include "io/GridWriter.hpp"

#include <fstream>
#include <stdexcept>

void GridWriter::write(const Grid& grid, const std::string& path) const
{
    std::ofstream file(path);
    if (!file)
    {
        throw std::runtime_error("impossible d'écrire le fichier \"" + path + "\"");
    }
    write(grid, file);
}

void GridWriter::write(const Grid& grid, std::ostream& output) const
{
    output << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            if (col > 0)
            {
                output << ' ';
            }
            output << (grid.cellAt(row, col).isAlive() ? 1 : 0);
        }
        output << '\n';
    }
}
