#pragma once

#include "Motif.hpp"

// Remplit la grille au hasard (les obstacles ne sont pas modifies).
class MotifAleatoire : public Motif {
public:
    void appliquer(Grille& grille) const override;
};
