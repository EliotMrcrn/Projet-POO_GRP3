#include "core/Cell.hpp"

Cell::Cell(bool alive)
    : obstacle(false) {
    setAlive(alive);
}

bool Cell::isAlive() const noexcept {
    return !obstacle && state->isAlive();
}

void Cell::setAlive(bool alive) {
    if (obstacle) {
        alive = false;
    }

    if (alive) {
        state = std::make_shared<AliveState>();
    } else {
        state = std::make_shared<DeadState>();
    }
}

bool Cell::isObstacle() const noexcept {
    return obstacle;
}

void Cell::setObstacle(bool obstacle) {
    this->obstacle = obstacle;

    if (obstacle) {
        setAlive(false);
    }
}