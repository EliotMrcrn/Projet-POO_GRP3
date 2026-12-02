#include "Grille.h"

#include <stdexcept>
#include <utility>

Grille::Grille(int lignes, int colonnes)
    : lignes(lignes), colonnes(colonnes) {
    if (lignes <= 0 || colonnes <= 0) {
        throw std::invalid_argument("Les dimensions de la grille doivent etre positives");
    }
    cellules.resize(lignes);
    for (int l = 0; l < lignes; ++l) {
        cellules[l].resize(colonnes);
    }
}

bool Grille::estVivante(int ligne, int colonne) const {
    return cellules[ligne][colonne].estVivante();
}

void Grille::definirEtat(int ligne, int colonne, std::unique_ptr<EtatCellule> etat) {
    cellules[ligne][colonne].definirEtat(std::move(etat));
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) {
                continue;
            }
            int l = ligne + dl;
            int c = colonne + dc;
            if (l >= 0 && l < lignes && c >= 0 && c < colonnes && estVivante(l, c)) {
                ++total;
            }
        }
    }
    return total;
}

// On lit l'ancienne generation pour construire une nouvelle grille :
// ainsi une cellule deja mise a jour ne fausse pas le calcul de ses voisines.
Grille Grille::genererSuivante(const Regle& regle) const {
    Grille suivante(lignes, colonnes);
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            suivante.definirEtat(
                l, c, regle.calculerEtatSuivant(cellules[l][c], compterVoisinesVivantes(l, c)));
        }
    }
    return suivante;
}

bool Grille::estEgale(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            if (estVivante(l, c) != autre.estVivante(l, c)) {
                return false;
            }
        }
    }
    return true;
}
