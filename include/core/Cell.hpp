#ifndef CELL_HPP
#define CELL_HPP

#include "CellState.hpp"
#include <memory>

class Cell {
private:
    std::shared_ptr<const CellState> state;

public:
    explicit Cell(bool alive = false);

    bool isAlive() const noexcept;

    void setAlive(bool alive);
};

#endif