#pragma once

// Parametres de la simulation modifiables par l'utilisateur.
struct EtatSimulation {
    float delai = 0.5f;     // secondes entre deux generations
    bool enPause = false;
    bool parallele = false;
};
