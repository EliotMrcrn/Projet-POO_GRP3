#include "MotifForme.hpp"

#include <cstddef>

void MotifForme::appliquer(Grille& grille) const {
    grille.vider();

    const int lignes = static_cast<int>(grille.obtenirLignes());
    const int colonnes = static_cast<int>(grille.obtenirColonnes());
    const int ligneCentre = lignes / 2;
    const int colonneCentre = colonnes / 2;

    const std::vector<DecalageCellule> cellules = decalages();

    // Le motif doit tenir entierement dans la grille, sinon on ne place rien.
    for (const DecalageCellule& decalage : cellules) {
        const int ligne = ligneCentre + decalage.ligne;
        const int colonne = colonneCentre + decalage.colonne;

        if (ligne < 0 || ligne >= lignes || colonne < 0 || colonne >= colonnes) {
            return;
        }
    }

    for (const DecalageCellule& decalage : cellules) {
        grille.obtenirCellule(static_cast<std::size_t>(ligneCentre + decalage.ligne),
                static_cast<std::size_t>(colonneCentre + decalage.colonne))
            .definirVivante(true);
    }
}
