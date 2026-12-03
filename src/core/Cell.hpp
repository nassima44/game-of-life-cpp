#pragma once

class CellState;
class Rule;

// Une cellule de la grille.
// La mise à jour se fait en 2 phases pour que toutes les cellules changent en même temps :
//   1) prepareNext() calcule le prochain état (sans changer l'état actuel)
//   2) commit() applique le prochain état
class Cell
{
public:
    explicit Cell(bool alive = false);

    bool isAlive() const;
    void setAlive(bool alive);

    void prepareNext(const Rule& rule, int aliveNeighbours);
    bool commit(); // renvoie true si l'état a changé

private:
    static const CellState* stateFor(bool alive);

    const CellState* current; // état actuel
    const CellState* next;    // état à l'itération suivante
};
