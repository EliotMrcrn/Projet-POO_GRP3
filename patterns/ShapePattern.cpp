#include "ShapePattern.hpp"

#include <cstddef>

void ShapePattern::apply(Grid& grid) const {
    grid.clear();

    const int rows = static_cast<int>(grid.getRows());
    const int cols = static_cast<int>(grid.getCols());
    const int centerRow = rows / 2;
    const int centerCol = cols / 2;

    const std::vector<CellOffset> cells = offsets();

    // Le motif doit tenir entierement dans la grille, sinon on ne place rien.
    for (const CellOffset& offset : cells) {
        const int row = centerRow + offset.row;
        const int col = centerCol + offset.col;

        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            return;
        }
    }

    for (const CellOffset& offset : cells) {
        grid.at(static_cast<std::size_t>(centerRow + offset.row),
                static_cast<std::size_t>(centerCol + offset.col))
            .setAlive(true);
    }
}
