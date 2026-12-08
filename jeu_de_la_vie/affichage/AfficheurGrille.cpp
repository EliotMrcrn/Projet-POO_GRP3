#include "AfficheurGrille.hpp"

#include <cstddef>

AfficheurGrille::AfficheurGrille(float tailleCellule) : tailleCellule(tailleCellule) {}

void AfficheurGrille::afficher(sf::RenderWindow& fenetre, const Grille& grille) const {
    fenetre.clear(sf::Color::White);

    sf::RectangleShape cellule(sf::Vector2f(tailleCellule - 1.0f, tailleCellule - 1.0f));

    for (std::size_t ligne = 0; ligne < grille.obtenirLignes(); ++ligne) {
        for (std::size_t colonne = 0; colonne < grille.obtenirColonnes(); ++colonne) {
            if (grille.obtenirCellule(ligne, colonne).estObstacle()) {
                cellule.setFillColor(sf::Color::Red);
            } else if (grille.obtenirCellule(ligne, colonne).estVivante()) {
                cellule.setFillColor(sf::Color::Black);
            } else {
                continue;
            }

            cellule.setPosition(sf::Vector2f(static_cast<float>(colonne) * tailleCellule,
                                          static_cast<float>(ligne) * tailleCellule));

            fenetre.draw(cellule);
        }
    }

    fenetre.display();
}
