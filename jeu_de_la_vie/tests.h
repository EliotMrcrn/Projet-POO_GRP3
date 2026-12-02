#pragma once

#include "Grille.h"

// Verifie que la grille obtenue apres n iterations a partir de "initiale"
// est identique a la grille "attendue".
bool testerGrille(Grille initiale, const Grille& attendue, int n);

// Lance tous les tests. Renvoie 0 si tout est correct, 1 sinon.
int lancerTests();
