#pragma once

#include <map>
#include <memory>

#include <SFML/Graphics.hpp>

#include "../core/Game.hpp"
#include "../patterns/Pattern.hpp"
#include "SimulationState.hpp"

// Traduit les evenements clavier et souris en actions sur le jeu.
class InputHandler {
public:
    InputHandler(Game& game, float cellSize);

    void handle(const sf::Event& event);

    const SimulationState& getState() const { return state; }

private:
    void handleKey(const sf::Event::KeyPressed& keyEvent);
    void handleMouse(const sf::Event::MouseButtonPressed& mouseEvent);
    void registerPattern(sf::Keyboard::Key key, std::unique_ptr<Pattern> pattern);

    Game& game;
    float cellSize;
    SimulationState state;
    std::map<sf::Keyboard::Key, std::unique_ptr<Pattern>> patterns;
};
