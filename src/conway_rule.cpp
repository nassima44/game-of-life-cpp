#include "conway_rule.hpp"

bool ConwayRule::ShouldBeAlive(bool alive, int neighbours) const
{
    if (alive)
    {
        // une cellule vivante reste vivante avec 2 ou 3 voisines vivantes,
        // sinon elle meurt (trop seule ou trop entourée)
        return neighbours == 2 || neighbours == 3;
    }

    // une cellule morte devient vivante avec exactement 3 voisines vivantes
    return neighbours == 3;
}
