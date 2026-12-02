#include "FichierGrille.h"

#include <fstream>
#include <memory>
#include <stdexcept>

Grille FichierGrille::lire(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    int lignes = 0;
    int colonnes = 0;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        throw std::runtime_error("Premiere ligne invalide : attendu \"lignes colonnes\"");
    }

    Grille grille(lignes, colonnes);
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            int valeur = 0;
            if (!(fichier >> valeur) || (valeur != 0 && valeur != 1)) {
                throw std::runtime_error("Matrice invalide : valeur 0 ou 1 attendue en ligne "
                                         + std::to_string(l + 1) + ", colonne "
                                         + std::to_string(c + 1));
            }
            if (valeur == 1) {
                grille.definirEtat(l, c, std::make_unique<EtatVivant>());
            }
        }
    }
    return grille;
}

void FichierGrille::ecrire(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ecrire dans le fichier : " + chemin);
    }

    fichier << grille.obtenirLignes() << ' ' << grille.obtenirColonnes() << '\n';
    for (int l = 0; l < grille.obtenirLignes(); ++l) {
        for (int c = 0; c < grille.obtenirColonnes(); ++c) {
            if (c > 0) {
                fichier << ' ';
            }
            fichier << (grille.estVivante(l, c) ? 1 : 0);
        }
        fichier << '\n';
    }
}
