#include "core/Game.hpp"
#include "rules/LifeRule.hpp"

#include <SFML/Graphics.hpp>

#include <iostream>
#include <memory>
#include <fstream>
#include <stdexcept>

Grid loadGrid(const std::string& filename) {

    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Impossible d'ouvrir la grille.");
    }

    std::size_t rows;
    std::size_t cols;

    if (!(file >> rows >> cols) || rows == 0 || cols == 0) {
        throw std::runtime_error("Dimensions invalides.");
    }

    Grid grid(rows, cols);

    for (std::size_t i = 0; i < rows; ++i) {

        for (std::size_t j = 0; j < cols; ++j) {

            int value;

            if (!(file >> value) || (value != 0 && value != 1)) {
                throw std::runtime_error("Valeur de cellule invalide.");
            }

            grid.at(i, j).setAlive(value == 1);
        }
    }

    return grid;
}

void renderGrid(
    sf::RenderWindow& window,
    const Grid& grid,
    float cellSize
) {

    window.clear(sf::Color::White);

    sf::RectangleShape cell(
        sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f)
    );

    cell.setFillColor(sf::Color::Black);

    for (std::size_t row = 0; row < grid.getRows(); ++row) {

        for (std::size_t col = 0; col < grid.getCols(); ++col) {

            if (grid.at(row, col).isAlive()) {

                cell.setPosition(
                    static_cast<float>(col) * cellSize,
                    static_cast<float>(row) * cellSize
                );

                window.draw(cell);
            }
        }
    }

    window.display();
}

int main() {

    try {

        Grid grid = loadGrid("data/grille.txt");

        auto rule = std::make_shared<LifeRule>();

        Game game(grid, rule);

        const float cellSize = 10.0f;

        unsigned int width =
            static_cast<unsigned int>(grid.getCols() * cellSize);

        unsigned int height =
            static_cast<unsigned int>(grid.getRows() * cellSize);

        sf::RenderWindow window(
            sf::VideoMode(width, height),
            "Jeu de la vie - Conway"
        );

        window.setFramerateLimit(60);

        sf::Clock clock;

        float delay = 0.5f;

        while (window.isOpen()) {

            sf::Event event;

            while (window.pollEvent(event)) {

                if (event.type == sf::Event::Closed) {
                    window.close();
                }

                // Espace : mettre en pause ou reprendre.
                if (event.type == sf::Event::KeyPressed &&
                    event.key.code == sf::Keyboard::Space) {

                    delay = (delay == 0.0f) ? 0.5f : 0.0f;
                }
            }

            // Calculer une génération à intervalle régulier.
            if (delay > 0.0f &&
                clock.getElapsedTime().asSeconds() >= delay) {

                bool changed = game.nextGeneration();

                clock.restart();

                if (!changed) {
                    delay = 0.0f;

                    std::cout << "La simulation est stable.\n";
                }
            }

            renderGrid(window, game.getGrid(), cellSize);
        }
    }
    catch (const std::exception& exception) {

        std::cerr << "ERREUR : "
                  << exception.what()
                  << '\n';

        return 1;
    }

    return 0;
}