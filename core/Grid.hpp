#ifndef GRID_HPP
#define GRID_HPP

#include "Cell.hpp"

#include <vector>
#include <cstddef>

class Grid {
private:
    std::size_t rows;
    std::size_t cols;

    bool toroidal;

    std::vector<std::vector<Cell>> cells;

public:
    Grid(std::size_t rows, std::size_t cols);

    std::size_t getRows() const noexcept;

    std::size_t getCols() const noexcept;

    Cell& at(std::size_t row, std::size_t col);

    const Cell& at(std::size_t row, std::size_t col) const;

    int countAliveNeighbors(
        std::size_t row,
        std::size_t col
    ) const;

    void setToroidal(bool enabled);

    bool isToroidal() const noexcept;

    void clear();

    bool operator==(const Grid& other) const;
};

#endif