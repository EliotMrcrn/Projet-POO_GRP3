#include "AfficheurConsole.h"

#include <filesystem>
#include <iostream>

#include "FichierGrille.h"

AfficheurConsole::AfficheurConsole(const std::string& dossierSortie)
    : dossierSortie(dossierSortie) {
    std::filesystem::create_directories(dossierSortie);
}

void AfficheurConsole::afficher(const Grille& grille, int iteration) {
    const std::string chemin =
        dossierSortie + "/iteration_" + std::to_string(iteration) + ".txt";
    FichierGrille::ecrire(grille, chemin);
    std::cout << "Iteration " << iteration << " ecrite dans " << chemin << '\n';
}
