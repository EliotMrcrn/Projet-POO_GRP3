#pragma once

#include <memory>
#include <string>

#include <SFML/Graphics.hpp>

#include "coeur/Jeu.hpp"
#include "affichage/AfficheurGrille.hpp"
#include "affichage/GestionnaireEntrees.hpp"

// Assemble le jeu, la fenetre, l'affichage et la gestion des entrees,
// puis execute la boucle principale.
class Application {
public:
    explicit Application(const std::string& fichierGrille);

    void lancer();

private:
    static float calculerTailleCellule(const Grille& grille);

    std::unique_ptr<Jeu> jeu;
    float tailleCellule;
    std::unique_ptr<sf::RenderWindow> fenetre;
    std::unique_ptr<AfficheurGrille> afficheur;
    std::unique_ptr<GestionnaireEntrees> entrees;
    sf::Clock horlogeSimulation;
};
