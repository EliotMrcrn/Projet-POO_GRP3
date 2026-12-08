#pragma once

#include <SFML/Graphics.hpp>

#include "../coeur/Jeu.hpp"

// Dessine une grille dans une fenetre SFML (aucune logique de jeu ici).
class AfficheurGrille {
public:
    explicit AfficheurGrille(float tailleCellule);

    void afficher(sf::RenderWindow& fenetre, const Grille& grille) const;

private:
    float tailleCellule;
};
