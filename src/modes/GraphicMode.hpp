#pragma once

#include <string>

#include <SFML/Graphics.hpp>

#include "modes/Mode.hpp"

// Mode graphique (SFML).
// C'est la SEULE classe du projet qui utilise SFML :
// la logique du jeu ne sait pas comment elle est affichée.
//
// Commandes : Haut = plus rapide, Bas = plus lent, Espace = pause, Échap = quitter.
class GraphicMode : public Mode
{
public:
    explicit GraphicMode(int delayMs);
    void run(Game& game) override;

private:
    void handleEvents(sf::RenderWindow& window);
    void draw(sf::RenderWindow& window, const Grid& grid) const;
    void updateTitle(sf::RenderWindow& window, const Game& game, bool stable);
    static int computeCellSize(const Grid& grid);

    sf::Time delay;     // durée entre deux itérations
    bool paused;
    int cellSize;       // taille d'une cellule à l'écran, en pixels
    std::string title;  // titre actuel de la fenêtre
};
