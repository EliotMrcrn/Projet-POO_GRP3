#include "coeur/Cellule.hpp"

Cellule::Cellule(bool vivante)
    : obstacle(false) {
    definirVivante(vivante);
}

bool Cellule::estVivante() const noexcept {
    return !obstacle && etat->estVivante();
}

void Cellule::definirVivante(bool vivante) {
    if (obstacle) {
        vivante = false;
    }

    if (vivante) {
        etat = std::make_shared<EtatVivant>();
    } else {
        etat = std::make_shared<EtatMort>();
    }
}

bool Cellule::estObstacle() const noexcept {
    return obstacle;
}

void Cellule::definirObstacle(bool obstacle) {
    this->obstacle = obstacle;

    if (obstacle) {
        definirVivante(false);
    }
}