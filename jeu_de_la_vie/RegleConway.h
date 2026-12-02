#pragma once

#include <memory>

#include "Regle.h"

// Regles classiques du jeu de la vie de Conway.
class RegleConway : public Regle {
public:
    std::unique_ptr<EtatCellule> calculerEtatSuivant(
        const Cellule& cellule, int voisinesVivantes) const override {
        bool vivanteDemain;
        if (cellule.estVivante()) {
            vivanteDemain = (voisinesVivantes == 2 || voisinesVivantes == 3);
        } else {
            vivanteDemain = (voisinesVivantes == 3);
        }
        if (vivanteDemain) {
            return std::make_unique<EtatVivant>();
        }
        return std::make_unique<EtatMort>();
    }
};
