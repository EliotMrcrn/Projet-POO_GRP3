#ifndef ETAT_CELLULE_HPP
#define ETAT_CELLULE_HPP

class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    virtual bool estVivante() const noexcept = 0;
};

class EtatVivant final : public EtatCellule {
public:
    bool estVivante() const noexcept override;
};

class EtatMort final : public EtatCellule {
public:
    bool estVivante() const noexcept override;
};

#endif