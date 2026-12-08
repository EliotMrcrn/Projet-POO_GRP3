#pragma once

#include <memory>
#include <string>

#include <SFML/Graphics.hpp>

#include "core/Game.hpp"
#include "gui/GridRenderer.hpp"
#include "gui/InputHandler.hpp"

// Assemble le jeu, la fenetre, l'affichage et la gestion des entrees,
// puis execute la boucle principale.
class Application {
public:
    explicit Application(const std::string& gridFile);

    void run();

private:
    static float computeCellSize(const Grid& grid);

    std::unique_ptr<Game> game;
    float cellSize;
    std::unique_ptr<sf::RenderWindow> window;
    std::unique_ptr<GridRenderer> renderer;
    std::unique_ptr<InputHandler> input;
    sf::Clock simulationClock;
};
