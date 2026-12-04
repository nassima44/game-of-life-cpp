#include "simulation.hpp"

#include <utility>
#include <vector>

Simulation::Simulation(const Rule* gameRule)
    : rule(gameRule),
      grid(),
      iteration(0)
{
}

bool Simulation::LoadFromFile(const GridFile& file, const std::string& filename)
{
    // c'est le fichier qui sait lire son format, la simulation lui demande juste
    if (!file.Load(filename, grid))
        return false;

    iteration = 0;
    return true;
}

void Simulation::SetGrid(const Grid& newGrid)
{
    grid = newGrid;
    iteration = 0;
}

int Simulation::CountLiveNeighbours(int row, int column) const
{
    int count = 0;

    // décalages pour aller chez les 8 voisines : {décalage de ligne, décalage de colonne}
    std::vector<std::pair<int, int>> offsets =
    {
        {-1, 0}, {1, 0},       // haut, bas
        {0, -1}, {0, 1},       // gauche, droite
        {-1, -1}, {-1, 1},     // diagonales du haut
        {1, -1}, {1, 1}        // diagonales du bas
    };

    for (const auto& offset : offsets)
    {
        // GetValue renvoie 1 si la voisine est vivante, 0 sinon.
        // Pour une cellule au bord, certaines voisines sont hors de la grille :
        // GetValue renvoie alors 0, donc elles ne comptent pas.
        // Il n'y a pas de modulo, les bords de la grille ne se rejoignent pas.
        count += grid.GetValue(
            row + offset.first,
            column + offset.second
        );
    }

    return count;
}

bool Simulation::Update()
{
    // Toutes les cellules doivent changer en même temps.
    // Si on modifiait la grille directement, les cellules suivantes compteraient
    // leurs voisines avec des valeurs déjà modifiées.
    // On lit donc uniquement l'ancienne grille, et on écrit le résultat dans
    // une grille temporaire (un brouillon).
    Grid tempGrid(grid.GetRows(), grid.GetColumns());
    bool changed = false;

    // on passe sur chaque cellule, ligne par ligne
    for (int row = 0; row < grid.GetRows(); row++)
    {
        for (int column = 0; column < grid.GetColumns(); column++)
        {
            int neighbours = CountLiveNeighbours(row, column);
            bool alive = (grid.GetValue(row, column) == 1);

            // on demande à la règle si la cellule doit vivre à l'étape suivante.
            // rule pointe vers une classe fille de Rule (ici ConwayRule) :
            // c'est sa version de ShouldBeAlive() qui répond
            bool nextAlive = rule->ShouldBeAlive(alive, neighbours);

            // on écrit dans le brouillon, pas dans la vraie grille
            tempGrid.SetValue(row, column, nextAlive ? 1 : 0);

            // on note si au moins une cellule a changé d'état
            if (nextAlive != alive)
                changed = true;
        }
    }

    // une fois toutes les cellules calculées, le brouillon devient la vraie grille
    grid = tempGrid;
    iteration++;

    // false veut dire que la grille n'a pas bougé : on pourra arrêter la simulation
    return changed;
}

const Grid& Simulation::GetGrid() const
{
    return grid;
}

int Simulation::GetIteration() const
{
    return iteration;
}
