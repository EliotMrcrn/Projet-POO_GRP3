#include "core/Game.hpp"

#include <stdexcept>
#include <utility>

Game::Game(
    const Grid& initialGrid,
    std::shared_ptr<const IRule> rule
)
    : grid(initialGrid),
      rule(std::move(rule)) {

    if (!this->rule) {
        throw std::invalid_argument(
            "La regle du jeu est obligatoire."
        );
    }
}

const Grid& Game::getGrid() const noexcept {
    return grid;
}

bool Game::nextGeneration() {

    // Création d'une nouvelle grille.
    Grid nextGrid(grid.getRows(), grid.getCols());

    for (std::size_t row = 0; row < grid.getRows(); ++row) {

        for (std::size_t col = 0; col < grid.getCols(); ++col) {

            const Cell& currentCell = grid.at(row, col);

            int neighbors =
                grid.countAliveNeighbors(row, col);

            AliveState aliveState;
            DeadState deadState;

            const CellState& currentState =
                currentCell.isAlive()
                ? static_cast<const CellState&>(aliveState)
                : static_cast<const CellState&>(deadState);

            bool nextState =
                rule->computeNextState(currentState, neighbors);

            nextGrid.at(row, col).setAlive(nextState);
        }
    }

    // Vérifier si la grille a changé.
    bool changed = !(grid == nextGrid);

    // Remplacer l'ancienne grille par la nouvelle.
    grid = std::move(nextGrid);

    return changed;
}