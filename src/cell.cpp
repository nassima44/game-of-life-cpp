#include "cell.hpp"

// constructeur : on règle l'état de départ avec le setter
Cell::Cell(bool alive)
{
    SetAlive(alive);
}

bool Cell::IsAlive() const
{
    // Polymorphisme : la cellule ne sait pas si elle pointe vers ALIVE ou DEAD,
    // elle pose juste la question à l'objet pointé.
    // Si c'est un AliveState, c'est sa version de IsAlive() qui répond (true),
    // si c'est un DeadState, c'est la sienne (false).
    return state->IsAlive();
}

void Cell::SetAlive(bool alive)
{
    // le & donne l'adresse de l'objet : c'est ce qu'on met dans un pointeur
    if (alive)
    {
        state = &ALIVE;
    }
    else
    {
        state = &DEAD;
    }
}
