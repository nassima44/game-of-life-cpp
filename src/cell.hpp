#pragma once

#include "cell_state.hpp"

// Une cellule de la grille.
//
// La cellule ne stocke pas directement "vivante" ou "morte" : elle garde un pointeur
// (une flèche) vers son état, qui montre soit ALIVE, soit DEAD.
// Pour changer l'état de la cellule, on change simplement la direction de la flèche.
class Cell
{
public:
    // par défaut (sans paramètre), une cellule est créée morte
    Cell(bool alive = false);

    // getter : demande à l'état pointé si la cellule est vivante
    bool IsAlive() const;

    // setter : fait pointer la cellule vers ALIVE ou vers DEAD
    void SetAlive(bool alive);

private:
    // pointeur vers la classe mère CellState : il peut montrer un AliveState
    // ou un DeadState, c'est ce qui permet le polymorphisme
    const CellState* state;
};
