#include "unit_tests.hpp"

#include <cstdio>
#include <fstream>
#include <iostream>

#include "conway_rule.hpp"
#include "simulation.hpp"
#include "text_grid_file.hpp"

bool UnitTests::CheckAfter(const Grid& initial, const Grid& expected, int iterations)
{
    // on crée une simulation avec les règles de Conway et la grille de départ
    ConwayRule rule;
    Simulation simulation(&rule);
    simulation.SetGrid(initial);

    // on calcule le nombre d'itérations demandé
    for (int i = 0; i < iterations; i++)
    {
        simulation.Update();
    }

    // puis on compare la grille obtenue avec la grille attendue
    bool success = simulation.GetGrid().Equals(expected);

    // en cas d'échec, on affiche les deux grilles pour voir la différence
    if (!success)
    {
        std::cout << "  Grille attendue :" << std::endl;
        PrintGrid(expected);
        std::cout << "  Grille obtenue :" << std::endl;
        PrintGrid(simulation.GetGrid());
    }

    return success;
}

bool UnitTests::RunAll()
{
    passed = 0;
    failed = 0;
    std::cout << "=== Tests unitaires ===" << std::endl;

    // Clignotant : une barre de 3 cellules qui passe d'horizontale à verticale
    // à chaque itération, puis revient comme au départ après 2 itérations.
    Grid blinkerH = MakeGrid({"00000",
                              "00000",
                              "01110",
                              "00000",
                              "00000"});
    Grid blinkerV = MakeGrid({"00000",
                              "00100",
                              "00100",
                              "00100",
                              "00000"});
    Report("Clignotant : horizontal -> vertical apres 1 iteration", CheckAfter(blinkerH, blinkerV, 1));
    Report("Clignotant : revient a l'etat de depart apres 2 iterations", CheckAfter(blinkerH, blinkerH, 2));

    // Bloc : un carré de 4 cellules. Chaque cellule a 3 voisines, elle survit,
    // et aucune case autour n'en a exactement 3 : il ne bouge jamais.
    Grid block = MakeGrid({"0000",
                           "0110",
                           "0110",
                           "0000"});
    Report("Bloc : identique apres 10 iterations", CheckAfter(block, block, 10));

    // Planeur : c'est l'exemple de l'énoncé. Tous les 4 itérations, il retrouve
    // sa forme mais décalée d'une case vers le bas et vers la droite.
    Grid glider = MakeGrid({"0010000000",
                            "0001000000",
                            "0111000000",
                            "0000000000",
                            "0000000000"});
    Grid gliderAfter4 = MakeGrid({"0000000000",
                                  "0001000000",
                                  "0000100000",
                                  "0011100000",
                                  "0000000000"});
    Report("Planeur : decale d'une case en diagonale apres 4 iterations", CheckAfter(glider, gliderAfter4, 4));

    // Cellule seule : elle a 0 voisine, elle meurt.
    Grid alone = MakeGrid({"000",
                           "010",
                           "000"});
    Grid empty = MakeGrid({"000",
                           "000",
                           "000"});
    Report("Cellule seule : morte apres 1 iteration", CheckAfter(alone, empty, 1));

    // Bords : une barre collée au bord du haut. Les bords ne se rejoignent pas,
    // donc rien ne doit apparaître sur la dernière ligne (ce serait le cas avec
    // une grille torique, où le haut et le bas sont voisins).
    Grid onTopEdge = MakeGrid({"01110",
                               "00000",
                               "00000",
                               "00000",
                               "00000"});
    Grid onTopEdgeAfter1 = MakeGrid({"00100",
                                     "00100",
                                     "00000",
                                     "00000",
                                     "00000"});
    Report("Bords : rien n'apparait sur la ligne du bas", CheckAfter(onTopEdge, onTopEdgeAfter1, 1));

    // Update() doit renvoyer false quand rien ne change (bloc),
    // et true quand la grille bouge (clignotant).
    ConwayRule rule;
    Simulation stableSimulation(&rule);
    stableSimulation.SetGrid(block);
    Report("Stabilite : Update() renvoie false si rien ne change", stableSimulation.Update() == false);

    Simulation movingSimulation(&rule);
    movingSimulation.SetGrid(blinkerH);
    Report("Evolution : Update() renvoie true si la grille change", movingSimulation.Update() == true);

    // Lecture de fichiers : un fichier correct doit donner la bonne grille,
    // et les fichiers incorrects doivent être refusés (Load renvoie false).
    Grid loaded;
    bool ok = LoadFromText("3 3\n0 1 0\n0 1 0\n0 1 0\n", loaded);
    Report("Lecture : un fichier correct donne la bonne grille",
           ok && loaded.Equals(MakeGrid({"010", "010", "010"})));

    std::cout << "  (les 3 messages d'erreur suivants sont normaux)" << std::endl;
    Report("Lecture : une valeur autre que 0 ou 1 est refusee", !LoadFromText("2 2\n0 1\n2 0\n", loaded));
    Report("Lecture : un fichier incomplet est refuse", !LoadFromText("2 2\n0 1\n1\n", loaded));
    Report("Lecture : une taille invalide est refusee", !LoadFromText("0 5\n", loaded));

    // Écriture puis relecture : si on écrit une grille puis qu'on relit le fichier,
    // on doit retrouver exactement la même grille.
    TextGridFile file;
    file.Save("test_temp.txt", glider);
    Grid reloaded;
    ok = file.Load("test_temp.txt", reloaded);
    std::remove("test_temp.txt");
    Report("Ecriture : la grille ecrite puis relue est identique", ok && reloaded.Equals(glider));

    std::cout << "=== " << passed << " reussi(s), " << failed << " echoue(s) ===" << std::endl;
    return failed == 0;
}

Grid UnitTests::MakeGrid(const std::vector<std::string>& lines)
{
    // chaque texte est une ligne, chaque caractère une cellule ("1" = vivante)
    int rows = lines.size();
    int columns = lines[0].size();
    Grid grid(rows, columns);

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            if (lines[row][column] == '1')
                grid.SetValue(row, column, 1);
        }
    }

    return grid;
}

bool UnitTests::LoadFromText(const std::string& content, Grid& grid)
{
    // on écrit le texte dans un fichier temporaire...
    std::ofstream out("test_temp.txt");
    out << content;
    out.close();

    // ...on le lit avec la vraie fonction de lecture...
    TextGridFile file;
    bool ok = file.Load("test_temp.txt", grid);

    // ...puis on supprime le fichier temporaire
    std::remove("test_temp.txt");
    return ok;
}

void UnitTests::PrintGrid(const Grid& grid)
{
    for (int row = 0; row < grid.GetRows(); row++)
    {
        std::cout << "  ";
        for (int column = 0; column < grid.GetColumns(); column++)
        {
            std::cout << grid.GetValue(row, column) << " ";
        }
        std::cout << std::endl;
    }
}

void UnitTests::Report(const std::string& name, bool success)
{
    if (success)
    {
        passed++;
        std::cout << "[OK]     " << name << std::endl;
    }
    else
    {
        failed++;
        std::cout << "[ECHEC]  " << name << std::endl;
    }
}
