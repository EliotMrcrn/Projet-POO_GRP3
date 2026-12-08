#pragma once

#include "../core/Game.hpp"

// Interface commune a tout ce qui sait remplir une grille (motifs, aleatoire...).
class Pattern {
public:
    virtual ~Pattern() = default;
    virtual void apply(Grid& grid) const = 0;
};
