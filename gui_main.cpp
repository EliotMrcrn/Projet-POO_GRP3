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
#include <optional>

// =====================================================
// CHARGEMENT DE LA GRILLE
// =====================================================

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

// =====================================================
// MOTIF : BLINKER
// =====================================================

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

// =====================================================
// MOTIF : GLIDER
// =====================================================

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

// =====================================================
// MOTIF : TOAD
// =====================================================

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

// =====================================================
// GENERATION ALEATOIRE
// =====================================================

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

// =====================================================
// AFFICHAGE GRAPHIQUE
// =====================================================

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
                sf::Vector2f(
                    static_cast<float>(col) * cellSize,
                    static_cast<float>(row) * cellSize
                )
            );

            window.draw(cell);
        }
    }

    window.display();
}

// =====================================================
// GESTION DES CLICS DE SOURIS
// =====================================================

void handleMouseClick(
    Game& game,
    const sf::Event::MouseButtonPressed& mouseEvent,
    float cellSize
) {

    int col = static_cast<int>(
        mouseEvent.position.x / cellSize
    );

    int row = static_cast<int>(
        mouseEvent.position.y / cellSize
    );

    if (row < 0 || col < 0 ||
        row >= static_cast<int>(game.getGrid().getRows()) ||
        col >= static_cast<int>(game.getGrid().getCols())) {

        return;
    }

    Cell& cell = game.getGrid().at(
        static_cast<std::size_t>(row),
        static_cast<std::size_t>(col)
    );

    // Clic gauche : activer ou désactiver une cellule.

    if (mouseEvent.button == sf::Mouse::Button::Left) {

        if (!cell.isObstacle()) {
            cell.setAlive(!cell.isAlive());
        }
    }

    // Clic droit : ajouter ou retirer un obstacle.

    else if (mouseEvent.button == sf::Mouse::Button::Right) {

        cell.setObstacle(!cell.isObstacle());
    }
}

// =====================================================
// PROGRAMME PRINCIPAL
// =====================================================

int main() {

    try {

        std::srand(
            static_cast<unsigned int>(std::time(nullptr))
        );

        // Chargement de la grille initiale.

        Grid grid = loadGrid("data/grille.txt");

        // Création de la règle du Jeu de la Vie.

        auto rule = std::make_shared<LifeRule>();

        Game game(grid, rule);

        // Dimensions de la fenêtre.

       // Dimensions maximales de la fenêtre.

const float maxWindowWidth = 1200.0f;
const float maxWindowHeight = 800.0f;

// Taille maximale souhaitée pour une cellule.

const float maxCellSize = 10.0f;

// Calcul automatique de la taille des cellules
// pour adapter la grille à la fenêtre.

float cellSize = std::min(
    maxCellSize,
    std::min(
        maxWindowWidth / static_cast<float>(grid.getCols()),
        maxWindowHeight / static_cast<float>(grid.getRows())
    )
);

// Éviter que les cellules deviennent trop petites.

cellSize = std::max(2.0f, cellSize);

// Dimensions réelles de la fenêtre.

unsigned int width =
    static_cast<unsigned int>(
        grid.getCols() * cellSize
    );

unsigned int height =
    static_cast<unsigned int>(
        grid.getRows() * cellSize
    );

        // Création de la fenêtre SFML 3.

        sf::RenderWindow window(
            sf::VideoMode(sf::Vector2u(width, height)),
            "Jeu de la vie - Conway"
        );

        window.setFramerateLimit(60);

        sf::Clock clock;

        // Paramètres de simulation.

        float delay = 0.5f;

        bool paused = false;
        bool parallel = false;

        // =================================================
        // BOUCLE PRINCIPALE
        // =================================================

        while (window.isOpen()) {

            // ---------------------------------------------
            // GESTION DES EVENEMENTS
            // ---------------------------------------------

            while (const std::optional event = window.pollEvent()) {

                // Fermeture de la fenêtre.

                if (event->is<sf::Event::Closed>()) {

                    window.close();
                }

                // -----------------------------------------
                // EVENEMENTS CLAVIER
                // -----------------------------------------

                if (const auto* keyEvent =
                    event->getIf<sf::Event::KeyPressed>()) {

                    switch (keyEvent->code) {

                        // Espace : pause / reprise.

                        case sf::Keyboard::Key::Space:

                            paused = !paused;
                            break;

                        // + : accélérer.

                        case sf::Keyboard::Key::Add:
                        case sf::Keyboard::Key::Equal:

                            delay = std::max(
                                0.05f,
                                delay - 0.05f
                            );

                            break;

                        // - : ralentir.

                        case sf::Keyboard::Key::Subtract:
                        case sf::Keyboard::Key::Hyphen:

                            delay = std::min(
                                2.0f,
                                delay + 0.05f
                            );

                            break;

                        // 1 : motif Blinker.

                        case sf::Keyboard::Key::Num1:

                            placeBlinker(game.getGrid());
                            break;

                        // 2 : motif Glider.

                        case sf::Keyboard::Key::Num2:

                            placeGlider(game.getGrid());
                            break;

                        // 3 : motif Toad.

                        case sf::Keyboard::Key::Num3:

                            placeToad(game.getGrid());
                            break;

                        // R : grille aléatoire.

                        case sf::Keyboard::Key::R:

                            randomizeGrid(game.getGrid());
                            break;

                        // C : vider la grille.

                        case sf::Keyboard::Key::C:

                            game.getGrid().clear();
                            break;

                        // T : activer / désactiver le mode torique.

                        case sf::Keyboard::Key::T:

                            game.getGrid().setToroidal(
                                !game.getGrid().isToroidal()
                            );

                            break;

                        // P : activer / désactiver le parallélisme.

                        case sf::Keyboard::Key::P:

                            parallel = !parallel;
                            break;

                        default:

                            break;
                    }
                }

                // -----------------------------------------
                // EVENEMENTS SOURIS
                // -----------------------------------------

                if (const auto* mouseEvent =
                    event->getIf<sf::Event::MouseButtonPressed>()) {

                    handleMouseClick(
                        game,
                        *mouseEvent,
                        cellSize
                    );
                }
            }

            // ---------------------------------------------
            // EVOLUTION DE LA SIMULATION
            // ---------------------------------------------

            if (!paused &&
                clock.getElapsedTime().asSeconds() >= delay) {

                game.nextGeneration(parallel);

                clock.restart();
            }

            // ---------------------------------------------
            // AFFICHAGE
            // ---------------------------------------------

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