#include "console_mode.hpp"

#include <filesystem>
#include <iostream>

ConsoleMode::ConsoleMode(int iterations, const std::string& folder)
    : maxIterations(iterations),
      outputFolder(folder)
{
}

void ConsoleMode::Run(Simulation& simulation)
{
    // crée le dossier de sortie s'il n'existe pas encore
    std::filesystem::create_directories(outputFolder);

    std::cout << "Mode console : " << maxIterations
              << " iteration(s), resultats dans " << outputFolder << std::endl;

    for (int i = 1; i <= maxIterations; i++)
    {
        // le mode console ne calcule rien lui-même : il demande à la simulation d'avancer
        bool changed = simulation.Update();

        // nom du fichier de cette itération, par exemple data/glider_out/iteration_3.txt
        // (to_string transforme le nombre i en texte pour pouvoir l'ajouter au nom)
        std::string filename = outputFolder + "/iteration_" + std::to_string(i) + ".txt";

        if (!file.Save(filename, simulation.GetGrid()))
        {
            std::cerr << "Erreur : impossible d'ecrire " << filename << std::endl;
            return;
        }

        // si la grille n'a pas changé, toutes les itérations suivantes seraient
        // identiques : on s'arrête, comme le demande l'énoncé
        if (!changed)
        {
            std::cout << "La grille n'evolue plus a l'iteration " << i << " : arret." << std::endl;
            return;
        }
    }

    std::cout << "Termine." << std::endl;
}
