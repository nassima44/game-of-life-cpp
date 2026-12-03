#pragma once

// Classe abstraite : une règle d'évolution des cellules.
// Pour changer de règles, on crée une nouvelle classe fille,
// sans modifier le reste du programme.
class Rule
{
public:
    virtual ~Rule() = default;

    // Renvoie true si la cellule doit être vivante à l'itération suivante.
    // alive           : la cellule est-elle vivante maintenant ?
    // aliveNeighbours : nombre de voisines vivantes (0 à 8)
    virtual bool shouldBeAlive(bool alive, int aliveNeighbours) const = 0;
};
