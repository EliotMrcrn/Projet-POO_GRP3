#include "Jeu.h"

#include <utility>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)), iteration(0) {}

bool Jeu::avancer() {
    Grille suivante = grille.genererSuivante(*regle);
    if (suivante.estEgale(grille)) {
        return false;
    }
    grille = std::move(suivante);
    ++iteration;
    return true;
}

void Jeu::lancer(Afficheur& afficheur, int nbMaxIterations) {
    afficheur.afficher(grille, iteration);
    while (afficheur.estOuvert() && iteration < nbMaxIterations) {
        if (!avancer()) {
            break;
        }
        afficheur.afficher(grille, iteration);
    }
}
