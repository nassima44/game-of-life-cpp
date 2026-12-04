#pragma once

#include "simulation.hpp"

// Une façon de faire tourner la simulation et d'en montrer le résultat.
//
// Mode est une classe abstraite avec une seule méthode, Run().
// Deux classes filles :
//   - ConsoleMode : écrit chaque itération dans un fichier texte
//   - GraphicMode : affiche la grille dans une fenêtre SFML
// Les deux utilisent la même simulation : seul l'affichage change.
class Mode
{
public:
    virtual ~Mode() = default;

    // le & : on reçoit la vraie simulation, pas une copie
    virtual void Run(Simulation& simulation) = 0;
};
