#pragma once

#include "core/Rule.hpp"

// Les règles classiques du jeu de la vie de Conway.
class ConwayRule : public Rule
{
public:
    bool shouldBeAlive(bool alive, int aliveNeighbours) const override;
};
