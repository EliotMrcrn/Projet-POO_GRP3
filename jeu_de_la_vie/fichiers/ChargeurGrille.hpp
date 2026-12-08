#pragma once

#include <string>

#include "../coeur/Jeu.hpp"

// Charge une grille depuis un fichier texte :
// premiere ligne "lignes colonnes", puis une matrice de 0 et de 1.
class ChargeurGrille {
public:
    Grille charger(const std::string& nomFichier) const;
};
