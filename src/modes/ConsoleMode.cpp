#include "modes/ConsoleMode.hpp"

#include <filesystem>
#include <iostream>
#include <utility>

ConsoleMode::ConsoleMode(int iterations, std::string directory)
    : maxIterations(iterations),
      outputDir(std::move(directory))
{
}

void ConsoleMode::run(Game& game)
{
    std::filesystem::create_directories(outputDir);
    std::cout << "Mode console : " << maxIterations << " itération(s) maximum, résultats dans "
              << outputDir << "/\n";

    for (int i = 0; i < maxIterations; ++i)
    {
        bool changed = game.step();

        std::filesystem::path file =
            std::filesystem::path(outputDir) / ("iteration_" + std::to_string(game.getIteration()) + ".txt");
        writer.write(game.getGrid(), file.string());

        if (!changed)
        {
            std::cout << "La grille n'évolue plus à l'itération " << game.getIteration() << " : arrêt.\n";
            return;
        }
    }
    std::cout << "Terminé : " << game.getIteration() << " itération(s) calculée(s).\n";
}
