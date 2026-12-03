#include "GameTester.hpp"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

#include "core/ConwayRule.hpp"
#include "core/Game.hpp"
#include "io/GridReader.hpp"
#include "io/GridWriter.hpp"

bool GameTester::checkAfter(const Grid& initial, const Grid& expected, int iterations) const
{
    Game game(initial, std::make_unique<ConwayRule>()); // le jeu travaille sur une copie
    for (int i = 0; i < iterations; ++i)
    {
        game.step();
    }

    bool success = (game.getGrid() == expected);
    if (!success)
    {
        GridWriter writer;
        std::cout << "    grille attendue :\n";
        writer.write(expected, std::cout);
        std::cout << "    grille obtenue :\n";
        writer.write(game.getGrid(), std::cout);
    }
    return success;
}

bool GameTester::runAll()
{
    passed = 0;
    failed = 0;
    std::cout << "=== Tests unitaires ===\n";

    // 1. Clignotant (oscillateur de période 2)
    Grid blinkerH = gridFrom({"00000",
                              "00000",
                              "01110",
                              "00000",
                              "00000"});
    Grid blinkerV = gridFrom({"00000",
                              "00100",
                              "00100",
                              "00100",
                              "00000"});
    report("Clignotant : horizontal -> vertical après 1 itération", checkAfter(blinkerH, blinkerV, 1));
    report("Clignotant : retour à l'état de départ après 2 itérations", checkAfter(blinkerH, blinkerH, 2));

    // 2. Bloc (structure stable)
    Grid block = gridFrom({"0000",
                           "0110",
                           "0110",
                           "0000"});
    report("Bloc : identique après 10 itérations", checkAfter(block, block, 10));

    // 3. Planeur de l'énoncé : après 4 itérations, il s'est décalé d'une case en diagonale
    Grid glider = gridFrom({"0010000000",
                            "0001000000",
                            "0111000000",
                            "0000000000",
                            "0000000000"});
    Grid gliderAfter4 = gridFrom({"0000000000",
                                  "0001000000",
                                  "0000100000",
                                  "0011100000",
                                  "0000000000"});
    report("Planeur : décalé d'une case en diagonale après 4 itérations", checkAfter(glider, gliderAfter4, 4));

    // 4. Cellule isolée : meurt de solitude
    Grid lonely = gridFrom({"000",
                            "010",
                            "000"});
    Grid empty = gridFrom({"000",
                           "000",
                           "000"});
    report("Cellule isolée : morte après 1 itération", checkAfter(lonely, empty, 1));

    // 5. Bords : la grille n'est pas torique (pas de voisine "de l'autre côté")
    Grid onTopEdge = gridFrom({"01110",
                               "00000",
                               "00000",
                               "00000",
                               "00000"});
    Grid onTopEdgeAfter1 = gridFrom({"00100",
                                     "00100",
                                     "00000",
                                     "00000",
                                     "00000"});
    report("Bords : rien n'apparaît sur la ligne du bas (grille non torique)",
           checkAfter(onTopEdge, onTopEdgeAfter1, 1));

    // 6. step() signale quand la grille n'évolue plus
    Game stableGame(block, std::make_unique<ConwayRule>());
    report("Stabilité : step() renvoie false si rien ne change", stableGame.step() == false);
    Game movingGame(blinkerH, std::make_unique<ConwayRule>());
    report("Évolution : step() renvoie true si la grille change", movingGame.step() == true);

    // 7. Lecture de fichier
    GridReader reader;
    std::istringstream validInput("3 3\n0 1 0\n0 1 0\n0 1 0\n");
    report("Lecture : un contenu valide donne la bonne grille",
           reader.read(validInput) == gridFrom({"010", "010", "010"}));

    auto readFails = [&reader](const std::string& content) {
        std::istringstream input(content);
        try
        {
            reader.read(input);
        }
        catch (const std::runtime_error&)
        {
            return true; // l'erreur a bien été détectée
        }
        return false;
    };
    report("Lecture : une valeur autre que 0 ou 1 est refusée", readFails("2 2\n0 1\n2 0\n"));
    report("Lecture : un fichier incomplet est refusé", readFails("2 2\n0 1\n1\n"));
    report("Lecture : une taille invalide est refusée", readFails("0 5\n"));
    report("Lecture : des valeurs en trop sont refusées", readFails("1 2\n0 1 1\n"));

    // 8. Écriture puis relecture : on retrouve la même grille
    std::stringstream buffer;
    GridWriter writer;
    writer.write(glider, buffer);
    report("Écriture : la grille écrite puis relue est identique", reader.read(buffer) == glider);

    std::cout << "=== " << passed << " réussi(s), " << failed << " échoué(s) ===\n";
    return failed == 0;
}

Grid GameTester::gridFrom(const std::vector<std::string>& lines)
{
    Grid grid(static_cast<int>(lines.size()), static_cast<int>(lines[0].size()));
    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            grid.cellAt(row, col).setAlive(lines[row][col] == '1');
        }
    }
    return grid;
}

void GameTester::report(const std::string& name, bool success)
{
    if (success)
    {
        ++passed;
        std::cout << "[OK]     " << name << '\n';
    }
    else
    {
        ++failed;
        std::cout << "[ECHEC]  " << name << '\n';
    }
}
