#pragma once

#include <vector>

#include "Motif.hpp"

// Decalage d'une cellule par rapport au centre de la grille.
struct DecalageCellule {
    int ligne;
    int colonne;
};

// Motif defini par la liste des cellules vivantes (patron de methode) :
// les classes filles ne fournissent que decalages(), le placement est commun.
class MotifForme : public Motif {
public:
    void appliquer(Grille& grille) const override;

protected:
    virtual std::vector<DecalageCellule> decalages() const = 0;
};
