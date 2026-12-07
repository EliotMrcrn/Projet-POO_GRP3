#pragma once

#include <vector>

#include "Pattern.hpp"

// Decalage d'une cellule par rapport au centre de la grille.
struct CellOffset {
    int row;
    int col;
};

// Motif defini par la liste des cellules vivantes (patron de methode) :
// les classes filles ne fournissent que offsets(), le placement est commun.
class ShapePattern : public Pattern {
public:
    void apply(Grid& grid) const override;

protected:
    virtual std::vector<CellOffset> offsets() const = 0;
};
