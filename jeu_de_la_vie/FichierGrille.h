#pragma once

#include <string>

#include "Grille.h"

// Lecture et ecriture d'une grille au format du sujet :
// premiere ligne "lignes colonnes", puis une matrice de 0 et de 1.
class FichierGrille {
public:
    static Grille lire(const std::string& chemin);
    static void ecrire(const Grille& grille, const std::string& chemin);
};
