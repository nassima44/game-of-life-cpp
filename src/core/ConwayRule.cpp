#include "core/ConwayRule.hpp"

bool ConwayRule::shouldBeAlive(bool alive, int aliveNeighbours) const
{
    if (alive)
    {
        // Une cellule vivante survit avec 2 ou 3 voisines, sinon elle meurt.
        return aliveNeighbours == 2 || aliveNeighbours == 3;
    }
    // Une cellule morte naît avec exactement 3 voisines.
    return aliveNeighbours == 3;
}
