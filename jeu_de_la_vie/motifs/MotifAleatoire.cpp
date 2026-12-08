#include "MotifAleatoire.hpp"

#include <cstddef>
#include <cstdlib>

void MotifAleatoire::appliquer(Grille& grille) const {
    grille.vider();

    for (std::size_t ligne = 0; ligne < grille.obtenirLignes(); ++ligne) {
        for (std::size_t colonne = 0; colonne < grille.obtenirColonnes(); ++colonne) {
            if (!grille.obtenirCellule(ligne, colonne).estObstacle()) {
                grille.obtenirCellule(ligne, colonne).definirVivante(std::rand() % 2 == 1);
            }
        }
    }
}
