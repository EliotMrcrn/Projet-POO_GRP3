#pragma once

#include <SFML/Graphics.hpp>

#include "../core/Game.hpp"

// Dessine une grille dans une fenetre SFML (aucune logique de jeu ici).
class GridRenderer {
public:
    explicit GridRenderer(float cellSize);

    void render(sf::RenderWindow& window, const Grid& grid) const;

private:
    float cellSize;
};
