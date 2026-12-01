#include "core/Game.hpp"
#include "rules/LifeRule.hpp"

#include <SFML/Graphics.hpp>

#include <iostream>
#include <memory>
#include <fstream>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <algorithm>

Grid loadGrid(const std::string& filename) {

    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(
            "Impossible d'ouvrir la grille."
        );
    }

    std::size_t rows;
    std::size_t cols;

    if (!(file >> rows >> cols) ||
        rows == 0 ||
        cols == 0) {

        throw std::runtime_error(
            "Dimensions invalides."
        );
    }

    Grid grid(rows, cols);

    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {

            int value;

            if (!(file >> value) ||
                (value != 0 && value != 1)) {

                throw std::runtime_error(
                    "Valeur de cellule invalide."
                );
            }

            grid.at(row, col).setAlive(value == 1);
        }
    }

    return grid;
}

void placeBlinker(Grid& grid) {

    grid.clear();

    std::size_t row = grid.getRows() / 2;
    std::size_t col = grid.getCols() / 2;

    if (col > 0 && col + 1 < grid.getCols()) {

        grid.at(row, col - 1).setAlive(true);
        grid.at(row, col).setAlive(true);
        grid.at(row, col + 1).setAlive(true);
    }
}

void placeGlider(Grid& grid) {

    grid.clear();

    std::size_t row = grid.getRows() / 2;
    std::size_t col = grid.getCols() / 2;

    if (row + 2 < grid.getRows() &&
        col + 2 < grid.getCols()) {

        grid.at(row, col + 1).setAlive(true);

        grid.at(row + 1, col + 2).setAlive(true);

        grid.at(row + 2, col).setAlive(true);
        grid.at(row + 2, col + 1).setAlive(true);
        grid.at(row + 2, col + 2).setAlive(true);
    }
}

void placeToad(Grid& grid) {

    grid.clear();

    std::size_t row = grid.getRows() / 2;
    std::size_t col = grid.getCols() / 2;

    if (row + 1 < grid.getRows() &&
        col + 3 < grid.getCols()) {

        grid.at(row, col + 1).setAlive(true);
        grid.at(row, col + 2).setAlive(true);
        grid.at(row, col + 3).setAlive(true);

        grid.at(row + 1, col).setAlive(true);
        grid.at(row + 1, col + 1).setAlive(true);
        grid.at(row + 1, col + 2).setAlive(true);
    }
}

void randomizeGrid(Grid& grid) {

    grid.clear();

    for (std::size_t row = 0;
         row < grid.getRows();
         ++row) {

        for (std::size_t col = 0;
             col < grid.getCols();
             ++col) {

            if (!grid.at(row, col).isObstacle()) {

                grid.at(row, col).setAlive(
                    std::rand() % 2 == 1
                );
            }
        }
    }
}

void renderGrid(
    sf::RenderWindow& window,
    const Grid& grid,
    float cellSize
) {

    window.clear(sf::Color::White);

    sf::RectangleShape cell(
        sf::Vector2f(
            cellSize - 1.0f,
            cellSize - 1.0f
        )
    );

    for (std::size_t row = 0;
         row < grid.getRows();
         ++row) {

        for (std::size_t col = 0;
             col < grid.getCols();
             ++col) {

            if (grid.at(row, col).isObstacle()) {

                cell.setFillColor(sf::Color::Red);
            }

            else if (grid.at(row, col).isAlive()) {

                cell.setFillColor(sf::Color::Black);
            }

            else {

                continue;
            }

            cell.setPosition(
                static_cast<float>(col) * cellSize,
                static_cast<float>(row) * cellSize
            );

            window.draw(cell);
        }
    }

    window.display();
}

int main() {

    try {

        std::srand(
            static_cast<unsigned int>(std::time(nullptr))
        );

        Grid grid = loadGrid("data/grille.txt");

        auto rule = std::make_shared<LifeRule>();

        Game game(grid, rule);

        const float cellSize = 10.0f;

        unsigned int width =
            static_cast<unsigned int>(
                grid.getCols() * cellSize
            );

        unsigned int height =
            static_cast<unsigned int>(
                grid.getRows() * cellSize
            );

        sf::RenderWindow window(
            sf::VideoMode(width, height),
            "Jeu de la vie - Conway"
        );

        window.setFramerateLimit(60);

        sf::Clock clock;

        float delay = 0.5f;

        bool paused = false;
        bool parallel = false;
        bool obstacleMode = false;

        while (window.isOpen()) {

            sf::Event event;

            while (window.pollEvent(event)) {

                if (event.type == sf::Event::Closed) {
                    window.close();
                }

                if (event.type == sf::Event::KeyPressed) {

                    switch (event.key.code) {

                        case sf::Keyboard::Space:
                            paused = !paused;
                            break;

                        case sf::Keyboard::Add:
                        case sf::Keyboard::Equal:
                            delay = std::max(
                                0.05f,
                                delay - 0.05f
                            );
                            break;

                        case sf::Keyboard::Subtract:
                            delay = std::min(
                                2.0f,
                                delay + 0.05f
                            );
                            break;

                        case sf::Keyboard::Num1:
                            placeBlinker(game.getGrid());
                            break;

                        case sf::Keyboard::Num2:
                            placeGlider(game.getGrid());
                            break;

                        case sf::Keyboard::Num3:
                            placeToad(game.getGrid());
                            break;

                        case sf::Keyboard::R:
                            randomizeGrid(game.getGrid());
                            break;

                        case sf::Keyboard::C:
                            game.getGrid().clear();
                            break;

                        case sf::Keyboard::T:
                            game.getGrid().setToroidal(
                                !game.getGrid().isToroidal()
                            );
                            break;

                        case sf::Keyboard::O:
                            obstacleMode = !obstacleMode;
                            break;

                        case sf::Keyboard::P:
                            parallel = !parallel;
                            break;

                        default:
                            break;
                    }
                }

                // Clic gauche : cellule vivante ou morte.
                if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button ==
                    sf::Mouse::Left) {

                    int col =
                        event.mouseButton.x / cellSize;

                    int row =
                        event.mouseButton.y / cellSize;

                    if (row >= 0 &&
                        col >= 0 &&
                        row < static_cast<int>(
                            game.getGrid().getRows()
                        ) &&
                        col < static_cast<int>(
                            game.getGrid().getCols()
                        )) {

                        Cell& cell =
                            game.getGrid().at(row, col);

                        if (!cell.isObstacle()) {
                            cell.setAlive(!cell.isAlive());
                        }
                    }
                }

                // Clic droit : obstacle.
                if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button ==
                    sf::Mouse::Right) {

                    int col =
                        event.mouseButton.x / cellSize;

                    int row =
                        event.mouseButton.y / cellSize;

                    if (row >= 0 &&
                        col >= 0 &&
                        row < static_cast<int>(
                            game.getGrid().getRows()
                        ) &&
                        col < static_cast<int>(
                            game.getGrid().getCols()
                        )) {

                        Cell& cell =
                            game.getGrid().at(row, col);

                        cell.setObstacle(
                            !cell.isObstacle()
                        );
                    }
                }
            }

            if (!paused &&
                clock.getElapsedTime().asSeconds() >= delay) {

                game.nextGeneration(parallel);

                clock.restart();
            }

            renderGrid(
                window,
                game.getGrid(),
                cellSize
            );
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