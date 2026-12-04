#pragma once

#include <string>

#include "mode.hpp"
#include "text_grid_file.hpp"

// Mode console : calcule les n premières itérations et écrit chacune
// dans un fichier iteration_i.txt, dans le dossier <nom_du_fichier>_out.
// Ces fichiers servent à vérifier que le calcul est juste.
class ConsoleMode : public Mode
{
public:
    // iterations : nombre d'itérations à calculer
    // folder     : dossier où écrire les fichiers
    ConsoleMode(int iterations, const std::string& folder);

    void Run(Simulation& simulation) override;

private:
    int maxIterations;
    std::string outputFolder;
    TextGridFile file; // sert à écrire chaque itération au format de l'énoncé
};
