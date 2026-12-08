#ifndef CELLULE_HPP
#define CELLULE_HPP

#include "EtatCellule.hpp"
#include <memory>

class Cellule {
private:
    std::shared_ptr<const EtatCellule> etat;
    bool obstacle;

public:
    explicit Cellule(bool vivante = false);

    bool estVivante() const noexcept;

    void definirVivante(bool vivante);

    bool estObstacle() const noexcept;

    void definirObstacle(bool obstacle);
};

#endif