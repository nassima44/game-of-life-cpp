#pragma once

#include <SFML/Graphics.hpp>

#include "mode.hpp"

// Mode graphique : affiche la grille dans une fenêtre et la fait évoluer.
//
// C'est la seule classe du projet qui utilise SFML. Le reste du programme
// (grille, cellules, règles, simulation) ne sait pas comment il est affiché.
//
// Commandes : flèche Haut pour aller plus vite, flèche Bas pour ralentir.
class GraphicMode : public Mode
{
public:
    // delay : temps entre deux itérations, en millisecondes
    GraphicMode(int delay);

    void Run(Simulation& simulation) override;

private:
    // dessine toutes les cellules de la grille dans la fenêtre
    void Draw(sf::RenderTarget& target, const Grid& grid) const;

    int delayMs;
};
