#include <cstdlib>
#include <iostream>
#include <string>

#include "console_mode.hpp"
#include "conway_rule.hpp"
#include "graphic_mode.hpp"
#include "simulation.hpp"
#include "text_grid_file.hpp"
#include "unit_tests.hpp"

// affiche comment lancer le programme (quand les arguments ne sont pas bons)
void PrintUsage()
{
    std::cout << "Utilisation :" << std::endl;
    std::cout << "  ./gameoflife <fichier> console <n>       calcule n iterations" << std::endl;
    std::cout << "  ./gameoflife <fichier> gui [delai_ms]    affichage graphique" << std::endl;
    std::cout << "  ./gameoflife --test                      tests unitaires" << std::endl;
}

// argc : nombre de mots tapés dans la commande
// argv : les mots eux-mêmes. Par exemple pour "./gameoflife data/glider.txt console 10" :
//   argv[0] = "./gameoflife", argv[1] = "data/glider.txt", argv[2] = "console", argv[3] = "10"
int main(int argc, char* argv[])
{
    // ./gameoflife --test : on lance seulement les tests unitaires
    if (argc == 2 && std::string(argv[1]) == "--test")
    {
        UnitTests tests;
        return tests.RunAll() ? 0 : 1;
    }

    // il faut au moins le fichier et le mode
    if (argc < 3)
    {
        PrintUsage();
        return 1;
    }

    std::string filename = argv[1];
    std::string modeName = argv[2];

    // On choisit la règle ici : pour tester d'autres règles, il suffirait de
    // créer une autre classe fille de Rule et de la donner à la simulation.
    ConwayRule rule;
    Simulation simulation(&rule);
    TextGridFile file;

    // lecture du fichier de départ. S'il est incorrect, Load a déjà affiché
    // la raison : on s'arrête (return 1 veut dire que le programme a échoué)
    if (!simulation.LoadFromFile(file, filename))
        return 1;

    // ./gameoflife <fichier> console <n> : le nombre d'itérations est obligatoire
    if (modeName == "console")
    {
        if (argc != 4)
        {
            PrintUsage();
            return 1;
        }

        int iterations = std::atoi(argv[3]); // atoi renvoie 0 si ce n'est pas un nombre
        if (iterations <= 0)
        {
            std::cerr << "Erreur : le nombre d'iterations doit etre un entier positif" << std::endl;
            return 1;
        }

        // dossier de sortie : on enlève l'extension et on ajoute "_out"
        // (data/glider.txt donne data/glider_out)
        std::string outputFolder = filename.substr(0, filename.find_last_of('.')) + "_out";

        ConsoleMode console(iterations, outputFolder);
        console.Run(simulation);
    }
    // ./gameoflife <fichier> gui [delai_ms] : le délai est facultatif, 100 ms par défaut
    else if (modeName == "gui")
    {
        int delay = 100;
        if (argc == 4)
            delay = std::atoi(argv[3]);

        if (delay <= 0)
        {
            std::cerr << "Erreur : le delai doit etre un entier positif" << std::endl;
            return 1;
        }

        GraphicMode graphic(delay);
        graphic.Run(simulation);
    }
    else
    {
        std::cerr << "Erreur : mode inconnu (utiliser console ou gui)" << std::endl;
        return 1;
    }

    return 0;
}
