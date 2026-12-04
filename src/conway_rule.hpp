#pragma once

#include "rule.hpp"

// Les règles du jeu de la vie de Conway, données dans l'énoncé.
// Hérite de Rule et donne sa réponse à ShouldBeAlive().
class ConwayRule : public Rule
{
public:
    bool ShouldBeAlive(bool alive, int neighbours) const override;
};
