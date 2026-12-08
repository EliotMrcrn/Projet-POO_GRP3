#pragma once

#include "../coeur/Jeu.hpp"

// Interface commune a tout ce qui sait remplir une grille (motifs, aleatoire...).
class Motif {
public:
    virtual ~Motif() = default;
    virtual void appliquer(Grille& grille) const = 0;
};
