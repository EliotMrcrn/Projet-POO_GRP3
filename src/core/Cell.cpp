#include "core/Cell.hpp"

Cell::Cell(bool alive) {
    setAlive(alive);
}

bool Cell::isAlive() const noexcept {
    return state->isAlive();
}

void Cell::setAlive(bool alive) {
    if (alive) {
        state = std::make_shared<AliveState>();
    } else {
        state = std::make_shared<DeadState>();
    }
}