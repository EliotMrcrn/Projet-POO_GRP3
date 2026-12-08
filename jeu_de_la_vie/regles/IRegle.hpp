#ifndef IREGLE_HPP
#define IREGLE_HPP

#include "coeur/EtatCellule.hpp"

class IRegle {
public:
    virtual ~IRegle() = default;

    virtual bool calculerEtatSuivant(
        const EtatCellule& etatCourant,
        int voisinesVivantes
    ) const = 0;
};

#endif