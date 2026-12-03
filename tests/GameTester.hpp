#pragma once

#include <string>
#include <vector>

#include "core/Grid.hpp"

// Tests unitaires du jeu de la vie.
// Lancement : ./gameoflife --test   (ou : make test)
class GameTester
{
public:
    // Fonction de test demandée par l'énoncé : part de "initial", calcule "iterations"
    // itérations et vérifie que la grille obtenue est égale à "expected".
    bool checkAfter(const Grid& initial, const Grid& expected, int iterations) const;

    // Lance tous les tests et affiche le bilan. Renvoie true si tout est réussi.
    bool runAll();

private:
    // Construit une grille à partir de lignes de texte, ex : {"010", "010", "010"}.
    static Grid gridFrom(const std::vector<std::string>& lines);

    void report(const std::string& name, bool success);

    int passed = 0;
    int failed = 0;
};
