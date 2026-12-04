#pragma once

#include <string>

#include "grid.hpp"
#include "grid_file.hpp"
#include "rule.hpp"

// La simulation : c'est elle qui fait avancer le jeu de la vie.
//
// Elle contient la grille et connaît la règle à appliquer.
// Elle ne s'occupe pas de l'affichage : le mode console et le mode graphique
// utilisent la même simulation, chacun montre le résultat à sa façon.
class Simulation
{
public:
    // la règle est donnée à la création (ici ConwayRule, dans le main)
    Simulation(const Rule* gameRule);

    // remplit la grille à partir d'un fichier, renvoie false si le fichier est incorrect
    bool LoadFromFile(const GridFile& file, const std::string& filename);

    // donne directement une grille de départ (utilisé par les tests)
    void SetGrid(const Grid& newGrid);

    // calcule l'itération suivante.
    // Renvoie true si au moins une cellule a changé, false si la grille n'évolue plus.
    bool Update();

    // compte les voisines vivantes d'une cellule (de 0 à 8)
    int CountLiveNeighbours(int row, int column) const;

    // getters
    const Grid& GetGrid() const;
    int GetIteration() const;

private:
    // pointeur vers la classe mère Rule : la simulation peut utiliser n'importe
    // quelle règle, il suffit de lui donner une autre classe fille
    const Rule* rule;

    Grid grid;
    int iteration; // numéro de l'itération en cours
};
