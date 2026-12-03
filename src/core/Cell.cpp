#include "core/Cell.hpp"

#include "core/CellState.hpp"
#include "core/Rule.hpp"

Cell::Cell(bool alive)
    : current(stateFor(alive)),
      next(current)
{
}

bool Cell::isAlive() const
{
    // Polymorphisme : "current" est un pointeur vers la classe mère CellState,
    // c'est la version de la vraie classe (AliveState ou DeadState) qui répond.
    return current->isAlive();
}

void Cell::setAlive(bool alive)
{
    current = stateFor(alive);
    next = current;
}

void Cell::prepareNext(const Rule& rule, int aliveNeighbours)
{
    // On calcule seulement le prochain état : l'état actuel ne change pas encore.
    next = stateFor(rule.shouldBeAlive(isAlive(), aliveNeighbours));
}

bool Cell::commit()
{
    bool changed = (next != current);
    current = next;
    return changed;
}

const CellState* Cell::stateFor(bool alive)
{
    if (alive)
    {
        return &AliveState::instance();
    }
    return &DeadState::instance();
}
