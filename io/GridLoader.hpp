#pragma once

#include <string>

#include "../core/Game.hpp"

// Charge une grille depuis un fichier texte :
// premiere ligne "lignes colonnes", puis une matrice de 0 et de 1.
class GridLoader {
public:
    Grid load(const std::string& filename) const;
};
