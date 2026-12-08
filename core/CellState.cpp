#include "core/CellState.hpp"

bool AliveState::isAlive() const noexcept {
    return true;
}

bool DeadState::isAlive() const noexcept {
    return false;
}