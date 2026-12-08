#ifndef GRILLE_HPP
#define GRILLE_HPP

#include "Cellule.hpp"

#include <vector>
#include <cstddef>

class Grille {
private:
    std::size_t lignes;
    std::size_t colonnes;

    bool torique;

    std::vector<std::vector<Cellule>> cellules;

public:
    Grille(std::size_t lignes, std::size_t colonnes);

    std::size_t obtenirLignes() const noexcept;

    std::size_t obtenirColonnes() const noexcept;

    Cellule& obtenirCellule(std::size_t ligne, std::size_t colonne);

    const Cellule& obtenirCellule(std::size_t ligne, std::size_t colonne) const;

    int compterVoisinesVivantes(
        std::size_t ligne,
        std::size_t colonne
    ) const;

    void definirTorique(bool active);

    bool estTorique() const noexcept;

    void vider();

    bool operator==(const Grille& autre) const;
};

#endif