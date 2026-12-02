#pragma once

// Interface commune a tous les etats possibles d'une cellule (polymorphisme).
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    virtual bool estVivante() const = 0;
};

class EtatVivant : public EtatCellule {
public:
    bool estVivante() const override { return true; }
};

class EtatMort : public EtatCellule {
public:
    bool estVivante() const override { return false; }
};
