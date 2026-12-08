#include "coeur/Grille.hpp"

#include <stdexcept>

Grille::Grille(std::size_t lignes, std::size_t colonnes)
    : lignes(lignes),
      colonnes(colonnes),
      torique(false),
      cellules(lignes, std::vector<Cellule>(colonnes)) {

    if (lignes == 0 || colonnes == 0) {
        throw std::invalid_argument(
            "Les dimensions doivent etre positives."
        );
    }
}

std::size_t Grille::obtenirLignes() const noexcept {
    return lignes;
}

std::size_t Grille::obtenirColonnes() const noexcept {
    return colonnes;
}

Cellule& Grille::obtenirCellule(std::size_t ligne, std::size_t colonne) {
    return cellules.at(ligne).at(colonne);
}

const Cellule& Grille::obtenirCellule(
    std::size_t ligne,
    std::size_t colonne
) const {
    return cellules.at(ligne).at(colonne);
}

void Grille::definirTorique(bool active) {
    torique = active;
}

bool Grille::estTorique() const noexcept {
    return torique;
}

void Grille::vider() {
    for (std::size_t ligne = 0; ligne < lignes; ++ligne) {
        for (std::size_t colonne = 0; colonne < colonnes; ++colonne) {
            if (!cellules[ligne][colonne].estObstacle()) {
                cellules[ligne][colonne].definirVivante(false);
            }
        }
    }
}

int Grille::compterVoisinesVivantes(
    std::size_t ligne,
    std::size_t colonne
) const {

    if (ligne >= lignes || colonne >= colonnes) {
        throw std::out_of_range("Position invalide.");
    }

    int total = 0;

    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {

            if (dl == 0 && dc == 0) {
                continue;
            }

            long long ligneVoisine =
                static_cast<long long>(ligne) + dl;

            long long colonneVoisine =
                static_cast<long long>(colonne) + dc;

            if (torique) {

                ligneVoisine =
                    (ligneVoisine + static_cast<long long>(lignes))
                    % static_cast<long long>(lignes);

                colonneVoisine =
                    (colonneVoisine + static_cast<long long>(colonnes))
                    % static_cast<long long>(colonnes);
            }

            else {

                if (ligneVoisine < 0 ||
                    colonneVoisine < 0 ||
                    ligneVoisine >= static_cast<long long>(lignes) ||
                    colonneVoisine >= static_cast<long long>(colonnes)) {

                    continue;
                }
            }

            if (cellules[
                    static_cast<std::size_t>(ligneVoisine)
                ][
                    static_cast<std::size_t>(colonneVoisine)
                ].estVivante()) {

                ++total;
            }
        }
    }

    return total;
}

bool Grille::operator==(const Grille& autre) const {

    if (lignes != autre.lignes ||
        colonnes != autre.colonnes ||
        torique != autre.torique) {

        return false;
    }

    for (std::size_t ligne = 0; ligne < lignes; ++ligne) {
        for (std::size_t colonne = 0; colonne < colonnes; ++colonne) {

            if (obtenirCellule(ligne, colonne).estVivante() !=
                autre.obtenirCellule(ligne, colonne).estVivante()) {

                return false;
            }

            if (obtenirCellule(ligne, colonne).estObstacle() !=
                autre.obtenirCellule(ligne, colonne).estObstacle()) {

                return false;
            }
        }
    }

    return true;
}