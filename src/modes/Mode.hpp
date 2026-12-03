#pragma once

#include "core/Game.hpp"

// Classe abstraite : une façon de faire tourner le jeu (console ou graphique).
// Le jeu (Game) ne connaît pas les modes : ce sont les modes qui pilotent le jeu.
class Mode
{
public:
    virtual ~Mode() = default;
    virtual void run(Game& game) = 0;
};
