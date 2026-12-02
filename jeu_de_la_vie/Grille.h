#pragma once

#include <memory>
#include <vector>

#include "Cellule.h"
#include "EtatCellule.h"
#include "Regle.h"

class Grille {
public:
    Grille(int lignes, int colonnes);

    int obtenirLignes() const { return lignes; }
    int obtenirColonnes() const { return colonnes; }

    bool estVivante(int ligne, int colonne) const;
    void definirEtat(int ligne, int colonne, std::unique_ptr<EtatCellule> etat);

    int compterVoisinesVivantes(int ligne, int colonne) const;
    Grille genererSuivante(const Regle& regle) const;
    bool estEgale(const Grille& autre) const;

private:
    int lignes;
    int colonnes;
    std::vector<std::vector<Cellule>> cellules;
};
