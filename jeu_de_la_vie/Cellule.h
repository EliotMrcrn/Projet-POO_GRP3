#pragma once

#include <memory>
#include <utility>

#include "EtatCellule.h"

// Une cellule delegue son comportement a son etat (pattern State).
class Cellule {
public:
    Cellule() : etat(std::make_unique<EtatMort>()) {}

    bool estVivante() const { return etat->estVivante(); }

    void definirEtat(std::unique_ptr<EtatCellule> nouvelEtat) {
        etat = std::move(nouvelEtat);
    }

private:
    std::unique_ptr<EtatCellule> etat;
};
