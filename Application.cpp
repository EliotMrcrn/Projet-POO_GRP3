#include "Application.hpp"

#include <algorithm>
#include <optional>

#include "io/GridLoader.hpp"
#include "rules/LifeRule.hpp"

namespace {

const float maxWindowWidth = 1200.0f;
const float maxWindowHeight = 800.0f;
const float maxCellSize = 10.0f;
const float minCellSize = 2.0f;

}  // namespace

Application::Application(const std::string& gridFile) {
    // Chargement de la grille initiale et creation du jeu.
    Grid grid = GridLoader().load(gridFile);
    auto rule = std::make_shared<LifeRule>();
    game = std::make_unique<Game>(grid, rule);

    cellSize = computeCellSize(grid);

    // Dimensions reelles de la fenetre.
    const unsigned int width =
        static_cast<unsigned int>(static_cast<float>(grid.getCols()) * cellSize);
    const unsigned int height =
        static_cast<unsigned int>(static_cast<float>(grid.getRows()) * cellSize);

    // Creation de la fenetre SFML 3.
    window = std::make_unique<sf::RenderWindow>(
        sf::VideoMode(sf::Vector2u(width, height)), "Jeu de la vie - Conway");
    window->setFramerateLimit(60);

    renderer = std::make_unique<GridRenderer>(cellSize);
    input = std::make_unique<InputHandler>(*game, cellSize);
}

// Adapte la taille des cellules pour que la grille tienne dans la fenetre.
float Application::computeCellSize(const Grid& grid) {
    const float size = std::min(
        maxCellSize,
        std::min(maxWindowWidth / static_cast<float>(grid.getCols()),
                 maxWindowHeight / static_cast<float>(grid.getRows())));

    // Eviter que les cellules deviennent trop petites.
    return std::max(minCellSize, size);
}

void Application::run() {
    while (window->isOpen()) {
        // Gestion des evenements.
        while (const std::optional event = window->pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window->close();
            }
            input->handle(*event);
        }

        // Evolution de la simulation.
        const SimulationState& state = input->getState();

        if (!state.paused &&
            simulationClock.getElapsedTime().asSeconds() >= state.delay) {
            game->nextGeneration(state.parallel);
            simulationClock.restart();
        }

        // Affichage.
        renderer->render(*window, game->getGrid());
    }
}
