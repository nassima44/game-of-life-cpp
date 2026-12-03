#pragma once

#include <memory>
#include <string>
#include <vector>

#include "modes/Mode.hpp"

// Point d'entrée du programme : lit les arguments, crée le jeu, choisit le mode.
//
// Utilisation :
//   ./gameoflife <fichier> console <n>       n itérations écrites dans <fichier>_out/
//   ./gameoflife <fichier> gui [delai_ms]    affichage graphique (délai par défaut : 100 ms)
//   ./gameoflife --test                      lance les tests unitaires
class Application
{
public:
    int run(int argc, char* argv[]);

private:
    std::unique_ptr<Mode> createMode(const std::vector<std::string>& args) const;
    static std::string outputDirFor(const std::string& inputPath);
    static int parsePositive(const std::string& text, const std::string& what);
    static void printUsage(const std::string& programName);
};
