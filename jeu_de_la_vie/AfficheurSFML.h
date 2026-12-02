#pragma once

#include <SFML/Graphics.hpp>

#include "Afficheur.h"

// Affiche la grille dans une fenetre SFML.
// Fleche haut : iterations plus rapides. Fleche bas : iterations plus lentes.
class AfficheurSFML : public Afficheur {
public:
    AfficheurSFML(int lignes, int colonnes, int tailleCellule = 10, int delaiMs = 100);
    void afficher(const Grille& grille, int iteration) override;
    bool estOuvert() const override { return fenetre.isOpen(); }
    void definirDelai(int ms);

private:
    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;
};
