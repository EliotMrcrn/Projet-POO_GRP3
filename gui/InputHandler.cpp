#include "InputHandler.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>

#include "../patterns/BlinkerPattern.hpp"
#include "../patterns/GliderPattern.hpp"
#include "../patterns/RandomPattern.hpp"
#include "../patterns/ToadPattern.hpp"

InputHandler::InputHandler(Game& game, float cellSize)
    : game(game), cellSize(cellSize) {
    registerPattern(sf::Keyboard::Key::Num1, std::make_unique<BlinkerPattern>());
    registerPattern(sf::Keyboard::Key::Num2, std::make_unique<GliderPattern>());
    registerPattern(sf::Keyboard::Key::Num3, std::make_unique<ToadPattern>());
    registerPattern(sf::Keyboard::Key::R, std::make_unique<RandomPattern>());
}

void InputHandler::registerPattern(sf::Keyboard::Key key, std::unique_ptr<Pattern> pattern) {
    patterns[key] = std::move(pattern);
}

void InputHandler::handle(const sf::Event& event) {
    if (const auto* keyEvent = event.getIf<sf::Event::KeyPressed>()) {
        handleKey(*keyEvent);
    }

    if (const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>()) {
        handleMouse(*mouseEvent);
    }
}

void InputHandler::handleKey(const sf::Event::KeyPressed& keyEvent) {
    switch (keyEvent.code) {
        // Espace : pause / reprise.
        case sf::Keyboard::Key::Space:
            state.paused = !state.paused;
            break;

        // + : accelerer.
        case sf::Keyboard::Key::Add:
        case sf::Keyboard::Key::Equal:
            state.delay = std::max(0.05f, state.delay - 0.05f);
            break;

        // - : ralentir.
        case sf::Keyboard::Key::Subtract:
        case sf::Keyboard::Key::Hyphen:
            state.delay = std::min(2.0f, state.delay + 0.05f);
            break;

        // C : vider la grille.
        case sf::Keyboard::Key::C:
            game.getGrid().clear();
            break;

        // T : activer / desactiver le mode torique.
        case sf::Keyboard::Key::T:
            game.getGrid().setToroidal(!game.getGrid().isToroidal());
            break;

        // P : activer / desactiver le parallelisme.
        case sf::Keyboard::Key::P:
            state.parallel = !state.parallel;
            break;

        // Autres touches : motif associe (1, 2, 3, R), s'il existe.
        default: {
            const auto pattern = patterns.find(keyEvent.code);
            if (pattern != patterns.end()) {
                pattern->second->apply(game.getGrid());
            }
            break;
        }
    }
}

void InputHandler::handleMouse(const sf::Event::MouseButtonPressed& mouseEvent) {
    const int col = static_cast<int>(mouseEvent.position.x / cellSize);
    const int row = static_cast<int>(mouseEvent.position.y / cellSize);

    if (row < 0 || col < 0 ||
        row >= static_cast<int>(game.getGrid().getRows()) ||
        col >= static_cast<int>(game.getGrid().getCols())) {
        return;
    }

    Cell& cell = game.getGrid().at(static_cast<std::size_t>(row),
                                   static_cast<std::size_t>(col));

    // Clic gauche : activer ou desactiver une cellule.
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
