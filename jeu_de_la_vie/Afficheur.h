#pragma once

#include "Grille.h"

// Interface de sortie : la logique du jeu ne connait ni la console ni SFML.
class Afficheur {
public:
    virtual ~Afficheur() = default;
    virtual void afficher(const Grille& grille, int iteration) = 0;
    virtual bool estOuvert() const { return true; }
};
