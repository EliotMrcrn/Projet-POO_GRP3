#include "rules/LifeRule.hpp"

bool LifeRule::computeNextState(
    const CellState& currentState,
    int aliveNeighbors
) const {

    // Une cellule vivante survit avec 2 ou 3 voisines.
    if (currentState.isAlive()) {

        return aliveNeighbors == 2 || aliveNeighbors == 3;
    }

    // Une cellule morte naît avec exactement 3 voisines.
    return aliveNeighbors == 3;
}