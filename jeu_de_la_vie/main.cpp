#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "AfficheurConsole.h"
#include "AfficheurSFML.h"
#include "FichierGrille.h"
#include "Jeu.h"
#include "RegleConway.h"
#include "tests.h"

namespace {

void afficherUsage(const char* programme) {
    std::cerr << "Usage :\n"
              << "  " << programme << " <fichier> [console|graphique] [nbIterations]\n"
              << "  " << programme << " --test\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--test") {
        return lancerTests();
    }
    if (argc < 2) {
        afficherUsage(argv[0]);
        return 1;
    }

    const std::string chemin = argv[1];
    const std::string mode = (argc > 2) ? argv[2] : "graphique";

    try {
        const int nbIterations = (argc > 3) ? std::stoi(argv[3]) : 100;
        if (nbIterations < 0) {
            throw std::invalid_argument("Le nombre d'iterations doit etre positif");
        }
        if (mode != "console" && mode != "graphique") {
            afficherUsage(argv[0]);
            return 1;
        }

        Grille grille = FichierGrille::lire(chemin);
        const int lignes = grille.obtenirLignes();
        const int colonnes = grille.obtenirColonnes();
        Jeu jeu(std::move(grille), std::make_unique<RegleConway>());

        std::unique_ptr<Afficheur> afficheur;
        if (mode == "console") {
            const std::string dossier =
                std::filesystem::path(chemin).stem().string() + "_out";
            afficheur = std::make_unique<AfficheurConsole>(dossier);
        } else {
            afficheur = std::make_unique<AfficheurSFML>(lignes, colonnes);
        }

        jeu.lancer(*afficheur, nbIterations);
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
    return 0;
}
