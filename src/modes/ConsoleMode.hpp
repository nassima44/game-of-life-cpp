#pragma once

#include <string>

#include "io/GridWriter.hpp"
#include "modes/Mode.hpp"

// Mode console : calcule les n premières itérations
// et écrit chacune dans un fichier du dossier de sortie.
class ConsoleMode : public Mode
{
public:
    ConsoleMode(int iterations, std::string directory);
    void run(Game& game) override;

private:
    int maxIterations;
    std::string outputDir;
    GridWriter writer;
};
