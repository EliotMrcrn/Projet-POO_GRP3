#include "core/Game.hpp"

#include <stdexcept>
#include <utility>
#include <vector>
#include <future>
#include <thread>
#include <algorithm>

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

Grid& Game::getGrid() noexcept {
    return grid;
}

bool Game::nextGeneration(bool parallel) {

    const std::size_t rows = grid.getRows();
    const std::size_t cols = grid.getCols();

    Grid nextGrid(rows, cols);

    nextGrid.setToroidal(grid.isToroidal());

    // Tableau temporaire des états futurs.
    std::vector<std::vector<int>> nextStates(
        rows,
        std::vector<int>(cols, 0)
    );

    auto computeRows = [&](std::size_t start,
                           std::size_t end) {

        for (std::size_t row = start;
             row < end;
             ++row) {

            for (std::size_t col = 0;
                 col < cols;
                 ++col) {

                const Cell& cell = grid.at(row, col);

                if (cell.isObstacle()) {
                    nextStates[row][col] = 0;
                    continue;
                }

                AliveState aliveState;
                DeadState deadState;

                const CellState& currentState =
                    cell.isAlive()
                    ? static_cast<const CellState&>(aliveState)
                    : static_cast<const CellState&>(deadState);

                int neighbors =
                    grid.countAliveNeighbors(row, col);

                bool nextState =
                    rule->computeNextState(
                        currentState,
                        neighbors
                    );

                nextStates[row][col] = nextState ? 1 : 0;
            }
        }
    };

    if (parallel && rows > 1) {

        unsigned int hardwareThreads =
            std::thread::hardware_concurrency();

        if (hardwareThreads == 0) {
            hardwareThreads = 2;
        }

        std::size_t threadCount =
            std::min<std::size_t>(
                hardwareThreads,
                rows
            );

        std::size_t rowsPerThread =
            rows / threadCount;

        std::vector<std::future<void>> tasks;

        for (std::size_t i = 0;
             i < threadCount;
             ++i) {

            std::size_t start =
                i * rowsPerThread;

            std::size_t end =
                (i == threadCount - 1)
                ? rows
                : start + rowsPerThread;

            tasks.push_back(
                std::async(
                    std::launch::async,
                    computeRows,
                    start,
                    end
                )
            );
        }

        for (auto& task : tasks) {
            task.get();
        }
    }

    else {
        computeRows(0, rows);
    }

    // Construire la nouvelle grille.
    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {

            if (grid.at(row, col).isObstacle()) {
                nextGrid.at(row, col).setObstacle(true);
            }

            else {
                nextGrid.at(row, col).setAlive(
                    nextStates[row][col] == 1
                );
            }
        }
    }

    bool changed = !(grid == nextGrid);

    grid = std::move(nextGrid);

    return changed;
}