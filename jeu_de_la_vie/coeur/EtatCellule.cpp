#include "coeur/EtatCellule.hpp"

bool EtatVivant::estVivante() const noexcept {
    return true;
}

bool EtatMort::estVivante() const noexcept {
    return false;
}