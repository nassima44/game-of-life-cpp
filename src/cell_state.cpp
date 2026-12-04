#include "cell_state.hpp"

// les deux seuls objets état du programme, partagés par toutes les cellules
const AliveState ALIVE;
const DeadState DEAD;

// une cellule vivante répond toujours "oui"
bool AliveState::IsAlive() const
{
    return true;
}

// une cellule morte répond toujours "non"
bool DeadState::IsAlive() const
{
    return false;
}
