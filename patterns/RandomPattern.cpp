#include "RandomPattern.hpp"

#include <cstddef>
#include <cstdlib>

void RandomPattern::apply(Grid& grid) const {
    grid.clear();

    for (std::size_t row = 0; row < grid.getRows(); ++row) {
        for (std::size_t col = 0; col < grid.getCols(); ++col) {
            if (!grid.at(row, col).isObstacle()) {
                grid.at(row, col).setAlive(std::rand() % 2 == 1);
            }
        }
    }
}
