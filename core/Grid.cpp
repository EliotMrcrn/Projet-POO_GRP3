#include "core/Grid.hpp"

#include <stdexcept>

Grid::Grid(std::size_t rows, std::size_t cols)
    : rows(rows),
      cols(cols),
      toroidal(false),
      cells(rows, std::vector<Cell>(cols)) {

    if (rows == 0 || cols == 0) {
        throw std::invalid_argument(
            "Les dimensions doivent etre positives."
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

const Cell& Grid::at(
    std::size_t row,
    std::size_t col
) const {
    return cells.at(row).at(col);
}

void Grid::setToroidal(bool enabled) {
    toroidal = enabled;
}

bool Grid::isToroidal() const noexcept {
    return toroidal;
}

void Grid::clear() {
    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {
            if (!cells[row][col].isObstacle()) {
                cells[row][col].setAlive(false);
            }
        }
    }
}

int Grid::countAliveNeighbors(
    std::size_t row,
    std::size_t col
) const {

    if (row >= rows || col >= cols) {
        throw std::out_of_range("Position invalide.");
    }

    int count = 0;

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {

            if (dr == 0 && dc == 0) {
                continue;
            }

            long long neighborRow =
                static_cast<long long>(row) + dr;

            long long neighborCol =
                static_cast<long long>(col) + dc;

            if (toroidal) {

                neighborRow =
                    (neighborRow + static_cast<long long>(rows))
                    % static_cast<long long>(rows);

                neighborCol =
                    (neighborCol + static_cast<long long>(cols))
                    % static_cast<long long>(cols);
            }

            else {

                if (neighborRow < 0 ||
                    neighborCol < 0 ||
                    neighborRow >= static_cast<long long>(rows) ||
                    neighborCol >= static_cast<long long>(cols)) {

                    continue;
                }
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

    if (rows != other.rows ||
        cols != other.cols ||
        toroidal != other.toroidal) {

        return false;
    }

    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {

            if (at(row, col).isAlive() !=
                other.at(row, col).isAlive()) {

                return false;
            }

            if (at(row, col).isObstacle() !=
                other.at(row, col).isObstacle()) {

                return false;
            }
        }
    }

    return true;
}