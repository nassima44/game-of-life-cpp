#pragma once

#include <memory>

#include "core/Grid.hpp"
#include "core/Rule.hpp"

// Le jeu : une grille + une règle.
// C'est la logique métier : cette classe ne sait rien de l'affichage.
class Game
{
public:
    Game(Grid initialGrid, std::unique_ptr<Rule> gameRule);

    // Calcule l'itération suivante. Renvoie true si au moins une cellule a changé.
    bool step();

    const Grid& getGrid() const;
    int getIteration() const;

private:
    Grid grid;
    std::unique_ptr<Rule> rule; // pointeur vers la classe mère : n'importe quelle règle convient
    int iteration;
};
