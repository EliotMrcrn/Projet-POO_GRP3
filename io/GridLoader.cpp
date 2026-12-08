#include "GridLoader.hpp"

#include <cstddef>
#include <fstream>
#include <stdexcept>

Grid GridLoader::load(const std::string& filename) const {
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Impossible d'ouvrir la grille.");
    }

    std::size_t rows;
    std::size_t cols;

    if (!(file >> rows >> cols) || rows == 0 || cols == 0) {
        throw std::runtime_error("Dimensions invalides.");
    }

    Grid grid(rows, cols);

    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {
            int value;

            if (!(file >> value) || (value != 0 && value != 1)) {
                throw std::runtime_error("Valeur de cellule invalide.");
            }

            grid.at(row, col).setAlive(value == 1);
        }
    }

    return grid;
}
