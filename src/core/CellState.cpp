#include "core/CellState.hpp"

bool AliveState::isAlive() const
{
    return true;
}

const AliveState& AliveState::instance()
{
    // "static" : l'objet est créé une seule fois, au premier appel,
    // puis le même objet est renvoyé à chaque appel suivant.
    static const AliveState state{};
    return state;
}

bool DeadState::isAlive() const
{
    return false;
}

const DeadState& DeadState::instance()
{
    static const DeadState state{};
    return state;
}
