#ifndef JEU_HPP
#define JEU_HPP

#include "Grille.hpp"
#include "regles/IRegle.hpp"

#include <memory>

class Jeu {
private:
    Grille grille;

    std::shared_ptr<const IRegle> regle;

public:
    Jeu(
        const Grille& grilleInitiale,
        std::shared_ptr<const IRegle> regle
    );

    const Grille& obtenirGrille() const noexcept;

    Grille& obtenirGrille() noexcept;

    bool genererSuivante(bool parallele = false);
};

#endif