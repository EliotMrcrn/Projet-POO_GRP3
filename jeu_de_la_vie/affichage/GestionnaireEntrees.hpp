#pragma once

#include <map>
#include <memory>

#include <SFML/Graphics.hpp>

#include "../coeur/Jeu.hpp"
#include "../motifs/Motif.hpp"
#include "EtatSimulation.hpp"

// Traduit les evenements clavier et souris en actions sur le jeu.
class GestionnaireEntrees {
public:
    GestionnaireEntrees(Jeu& jeu, float tailleCellule);

    void gerer(const sf::Event& evenement);

    const EtatSimulation& obtenirEtat() const { return etat; }

private:
    void gererTouche(const sf::Event::KeyPressed& evenementTouche);
    void gererSouris(const sf::Event::MouseButtonPressed& evenementSouris);
    void enregistrerMotif(sf::Keyboard::Key touche, std::unique_ptr<Motif> motif);

    Jeu& jeu;
    float tailleCellule;
    EtatSimulation etat;
    std::map<sf::Keyboard::Key, std::unique_ptr<Motif>> motifs;
};
