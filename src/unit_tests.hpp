#pragma once

#include <string>
#include <vector>

#include "grid.hpp"

// Tests unitaires du programme, lancés avec : ./gameoflife --test
//
// Un test unitaire vérifie automatiquement qu'une partie du programme donne
// le bon résultat : on connaît déjà la bonne réponse et on regarde si le
// programme trouve la même.
class UnitTests
{
public:
    // Fonction de test demandée par l'énoncé : part de la grille "initial",
    // calcule "iterations" itérations, et vérifie que le résultat est égal
    // à la grille "expected". Renvoie true si c'est le cas.
    bool CheckAfter(const Grid& initial, const Grid& expected, int iterations);

    // lance tous les tests, affiche [OK] ou [ECHEC] pour chacun et le bilan.
    // Renvoie true si tous les tests sont réussis.
    bool RunAll();

private:
    // crée une grille à partir de lignes de texte, par exemple {"010", "010", "010"} :
    // on voit directement le dessin de la grille dans le code des tests
    Grid MakeGrid(const std::vector<std::string>& lines);

    // écrit un texte dans un fichier temporaire puis essaie de le lire
    // (pour tester la lecture de fichiers corrects et incorrects)
    bool LoadFromText(const std::string& content, Grid& grid);

    // affiche une grille dans le terminal (utile quand un test échoue)
    void PrintGrid(const Grid& grid);

    // affiche le résultat d'un test et met à jour les compteurs
    void Report(const std::string& name, bool success);

    int passed = 0; // nombre de tests réussis
    int failed = 0; // nombre de tests échoués
};
