#pragma once

// Parametres de la simulation modifiables par l'utilisateur.
struct SimulationState {
    float delay = 0.5f;     // secondes entre deux generations
    bool paused = false;
    bool parallel = false;
};
