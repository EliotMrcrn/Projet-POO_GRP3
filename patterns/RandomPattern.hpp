#pragma once

#include "Pattern.hpp"

// Remplit la grille au hasard (les obstacles ne sont pas modifies).
class RandomPattern : public Pattern {
public:
    void apply(Grid& grid) const override;
};
