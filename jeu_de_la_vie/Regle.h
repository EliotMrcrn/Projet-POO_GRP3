#pragma once

#include <memory>

#include "Cellule.h"
#include "EtatCellule.h"

// Interface des regles d'evolution (pattern Strategy).
class Regle {
public:
    virtual ~Regle() = default;
    virtual std::unique_ptr<EtatCellule> calculerEtatSuivant(
        const Cellule& cellule, int voisinesVivantes) const = 0;
};
