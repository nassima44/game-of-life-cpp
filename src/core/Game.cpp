#include "core/Game.hpp"

#include <stdexcept>
#include <utility>

Game::Game(Grid initialGrid, std::unique_ptr<Rule> gameRule)
    : grid(std::move(initialGrid)),
      rule(std::move(gameRule)),
      iteration(0)
{
    if (!rule)
    {
        throw std::invalid_argument("le jeu a besoin d'une règle");
    }
}

bool Game::step()
{
    // Phase 1 : chaque cellule calcule son prochain état.
    // Personne ne change encore, donc tout le monde lit des états justes.
    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            int neighbours = grid.countAliveNeighbours(row, col);
            grid.cellAt(row, col).prepareNext(*rule, neighbours);
        }
    }

    // Phase 2 : toutes les cellules appliquent leur nouvel état.
    bool changed = false;
    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            if (grid.cellAt(row, col).commit())
            {
                changed = true;
            }
        }
    }

    ++iteration;
    return changed;
}

const Grid& Game::getGrid() const
{
    return grid;
}

int Game::getIteration() const
{
    return iteration;
}
