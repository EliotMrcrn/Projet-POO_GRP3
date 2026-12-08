#include "ChargeurGrille.hpp"

#include <cstddef>
#include <fstream>
#include <stdexcept>

Grille ChargeurGrille::charger(const std::string& nomFichier) const {
    std::ifstream fichier(nomFichier);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir la grille.");
    }

    std::size_t lignes;
    std::size_t colonnes;

    if (!(fichier >> lignes >> colonnes) || lignes == 0 || colonnes == 0) {
        throw std::runtime_error("Dimensions invalides.");
    }

    Grille grille(lignes, colonnes);

    for (std::size_t ligne = 0; ligne < lignes; ++ligne) {
        for (std::size_t colonne = 0; colonne < colonnes; ++colonne) {
            int valeur;

            if (!(fichier >> valeur) || (valeur != 0 && valeur != 1)) {
                throw std::runtime_error("Valeur de cellule invalide.");
            }

            grille.obtenirCellule(ligne, colonne).definirVivante(valeur == 1);
        }
    }

    return grille;
}
