#pragma once

#include <memory>

#include "Afficheur.h"
#include "Grille.h"
#include "Regle.h"

class Jeu {
public:
    Jeu(Grille grille, std::unique_ptr<Regle> regle);

    // Calcule une generation. Renvoie false si la grille n'a pas change.
    bool avancer();

    // Boucle principale : s'arrete quand la grille est stable,
    // apres nbMaxIterations iterations, ou quand l'afficheur est ferme.
    void lancer(Afficheur& afficheur, int nbMaxIterations);

    const Grille& obtenirGrille() const { return grille; }
    int obtenirIteration() const { return iteration; }

private:
    Grille grille;
    std::unique_ptr<Regle> regle;
    int iteration;
};
