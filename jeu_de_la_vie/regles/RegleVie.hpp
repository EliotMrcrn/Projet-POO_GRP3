#ifndef REGLE_VIE_HPP
#define REGLE_VIE_HPP

#include "IRegle.hpp"

class RegleVie final : public IRegle {
public:
    bool calculerEtatSuivant(
        const EtatCellule& etatCourant,
        int voisinesVivantes
    ) const override;
};

#endif