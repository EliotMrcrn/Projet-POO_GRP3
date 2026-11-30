#include "core/Grid.hpp"

#include <stdexcept>

Grid::Grid(std::size_t rows, std::size_t cols)
    : rows(rows),
      cols(cols),
      cells(rows, std::vector<Cell>(cols)) {

    if (rows == 0 || cols == 0) {
        throw std::invalid_argument(
            "Les dimensions de la grille doivent etre positives."
        );
    }
}

std::size_t Grid::getRows() const noexcept {
    return rows;
}

std::size_t Grid::getCols() const noexcept {
    return cols;
}

Cell& Grid::at(std::size_t row, std::size_t col) {
    return cells.at(row).at(col);
}

const Cell& Grid::at(std::size_t row, std::size_t col) const {
    return cells.at(row).at(col);
}

int Grid::countAliveNeighbors(
    std::size_t row,
    std::size_t col
) const {

    if (row >= rows || col >= cols) {
        throw std::out_of_range("Position invalide dans la grille.");
    }

    int count = 0;

    for (int dr = -1; dr <= 1; ++dr) {

        for (int dc = -1; dc <= 1; ++dc) {

            // Ne pas compter la cellule elle-même.
            if (dr == 0 && dc == 0) {
                continue;
            }

            long long neighborRow =
                static_cast<long long>(row) + dr;

            long long neighborCol =
                static_cast<long long>(col) + dc;

            // Les cellules situées hors de la grille
            // ne sont pas prises en compte.
            if (neighborRow < 0 ||
                neighborCol < 0 ||
                neighborRow >= static_cast<long long>(rows) ||
                neighborCol >= static_cast<long long>(cols)) {

                continue;
            }

            if (cells[
                    static_cast<std::size_t>(neighborRow)
                ][
                    static_cast<std::size_t>(neighborCol)
                ].isAlive()) {

                ++count;
            }
        }
    }

    return count;
}

bool Grid::operator==(const Grid& other) const {

    if (rows != other.rows || cols != other.cols) {
        return false;
    }

    for (std::size_t i = 0; i < rows; ++i) {

        for (std::size_t j = 0; j < cols; ++j) {

            if (at(i, j).isAlive() != other.at(i, j).isAlive()) {
                return false;
            }
        }
    }

    return true;
}