#include "regles/RegleVie.hpp"

bool RegleVie::calculerEtatSuivant(
    const EtatCellule& etatCourant,
    int voisinesVivantes
) const {

    // Une cellule vivante survit avec 2 ou 3 voisines.
    if (etatCourant.estVivante()) {

        return voisinesVivantes == 2 || voisinesVivantes == 3;
    }

    // Une cellule morte naît avec exactement 3 voisines.
    return voisinesVivantes == 3;
}