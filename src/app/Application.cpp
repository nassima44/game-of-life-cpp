#include "app/Application.hpp"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "GameTester.hpp"
#include "core/ConwayRule.hpp"
#include "core/Game.hpp"
#include "io/GridReader.hpp"
#include "modes/ConsoleMode.hpp"
#include "modes/GraphicMode.hpp"

int Application::run(int argc, char* argv[])
{
    std::vector<std::string> args(argv, argv + argc);

    try
    {
        if (args.size() == 2 && args[1] == "--test")
        {
            GameTester tester;
            return tester.runAll() ? 0 : 1;
        }
        if (args.size() < 3)
        {
            printUsage(args[0]);
            return 1;
        }

        // On vérifie d'abord les arguments du mode, puis on lit le fichier.
        std::unique_ptr<Mode> mode = createMode(args);

        GridReader reader;
        Grid grid = reader.read(args[1]);

        Game game(std::move(grid), std::make_unique<ConwayRule>());
        mode->run(game);
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Erreur : " << error.what() << '\n';
        return 1;
    }
}

std::unique_ptr<Mode> Application::createMode(const std::vector<std::string>& args) const
{
    const std::string& modeName = args[2];

    if (modeName == "console")
    {
        if (args.size() != 4)
        {
            throw std::invalid_argument("le mode console attend un nombre d'itérations : "
                                        + args[0] + " <fichier> console <n>");
        }
        int iterations = parsePositive(args[3], "le nombre d'itérations");
        return std::make_unique<ConsoleMode>(iterations, outputDirFor(args[1]));
    }

    if (modeName == "gui")
    {
        if (args.size() > 4)
        {
            throw std::invalid_argument("trop d'arguments : " + args[0] + " <fichier> gui [delai_ms]");
        }
        int delayMs = 100;
        if (args.size() == 4)
        {
            delayMs = parsePositive(args[3], "le délai");
        }
        return std::make_unique<GraphicMode>(delayMs);
    }

    throw std::invalid_argument("mode inconnu \"" + modeName + "\" (utiliser console ou gui)");
}

std::string Application::outputDirFor(const std::string& inputPath)
{
    // data/glider.txt  ->  data/glider_out
    std::filesystem::path path(inputPath);
    return (path.parent_path() / (path.stem().string() + "_out")).string();
}

int Application::parsePositive(const std::string& text, const std::string& what)
{
    int value = 0;
    std::size_t used = 0;
    try
    {
        value = std::stoi(text, &used);
    }
    catch (const std::exception&)
    {
        throw std::invalid_argument(what + " doit être un nombre entier (reçu : \"" + text + "\")");
    }
    if (used != text.size() || value <= 0)
    {
        throw std::invalid_argument(what + " doit être un entier strictement positif (reçu : \"" + text + "\")");
    }
    return value;
}

void Application::printUsage(const std::string& programName)
{
    std::cout << "Utilisation :\n"
              << "  " << programName << " <fichier> console <n>     calcule n itérations (fichiers dans <fichier>_out/)\n"
              << "  " << programName << " <fichier> gui [delai_ms]  affichage graphique (délai par défaut : 100 ms)\n"
              << "  " << programName << " --test                    lance les tests unitaires\n";
}
