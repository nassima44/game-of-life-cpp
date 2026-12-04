#pragma once

#include <vector>

#include "cell.hpp"

// La grille de cellules.
//
// Elle contient toutes les cellules dans un tableau à deux dimensions :
// cells[ligne][colonne]. Les lignes et les colonnes sont numérotées à partir de 0.
// La grille ne s'occupe pas de l'affichage, elle garde seulement les cellules.
class Grid
{
public:
    // crée une grille de newRows lignes et newColumns colonnes, toutes les cellules mortes
    Grid(int newRows = 0, int newColumns = 0);

    // change la taille de la grille (utilisé à la lecture du fichier)
    void Resize(int newRows, int newColumns);

    // getters : taille de la grille
    int GetRows() const;
    int GetColumns() const;

    // rend une cellule vivante (value = 1) ou morte (value = 0)
    void SetValue(int row, int column, int value);

    // renvoie 1 si la cellule est vivante, 0 si elle est morte.
    // En dehors de la grille, renvoie 0 : une case qui n'existe pas compte comme morte.
    int GetValue(int row, int column) const;

    // true si les deux grilles ont la même taille et les mêmes cellules vivantes
    // (utilisé par les tests pour comparer la grille obtenue et la grille attendue)
    bool Equals(const Grid& other) const;

private:
    int rows;
    int columns;

    // tableau de lignes, chaque ligne étant un tableau de cellules
    std::vector<std::vector<Cell>> cells;
};
