#include "GridRenderer.hpp"

#include <cstddef>

GridRenderer::GridRenderer(float cellSize) : cellSize(cellSize) {}

void GridRenderer::render(sf::RenderWindow& window, const Grid& grid) const {
    window.clear(sf::Color::White);

    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));

    for (std::size_t row = 0; row < grid.getRows(); ++row) {
        for (std::size_t col = 0; col < grid.getCols(); ++col) {
            if (grid.at(row, col).isObstacle()) {
                cell.setFillColor(sf::Color::Red);
            } else if (grid.at(row, col).isAlive()) {
                cell.setFillColor(sf::Color::Black);
            } else {
                continue;
            }

            cell.setPosition(sf::Vector2f(static_cast<float>(col) * cellSize,
                                          static_cast<float>(row) * cellSize));

            window.draw(cell);
        }
    }

    window.display();
}
