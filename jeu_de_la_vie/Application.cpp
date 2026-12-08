#include "Application.hpp"

#include <algorithm>
#include <optional>

#include "fichiers/ChargeurGrille.hpp"
#include "regles/RegleVie.hpp"

namespace {

const float largeurMaxFenetre = 1200.0f;
const float hauteurMaxFenetre = 800.0f;
const float tailleCelluleMax = 10.0f;
const float tailleCelluleMin = 2.0f;

}  // namespace

Application::Application(const std::string& fichierGrille) {
    // Chargement de la grille initiale et creation du jeu.
    Grille grille = ChargeurGrille().charger(fichierGrille);
    auto regle = std::make_shared<RegleVie>();
    jeu = std::make_unique<Jeu>(grille, regle);

    tailleCellule = calculerTailleCellule(grille);

    // Dimensions reelles de la fenetre.
    const unsigned int largeur =
        static_cast<unsigned int>(static_cast<float>(grille.obtenirColonnes()) * tailleCellule);
    const unsigned int hauteur =
        static_cast<unsigned int>(static_cast<float>(grille.obtenirLignes()) * tailleCellule);

    // Creation de la fenetre SFML 3.
    fenetre = std::make_unique<sf::RenderWindow>(
        sf::VideoMode(sf::Vector2u(largeur, hauteur)), "Jeu de la vie - Conway");
    fenetre->setFramerateLimit(60);

    afficheur = std::make_unique<AfficheurGrille>(tailleCellule);
    entrees = std::make_unique<GestionnaireEntrees>(*jeu, tailleCellule);
}

// Adapte la taille des cellules pour que la grille tienne dans la fenetre.
float Application::calculerTailleCellule(const Grille& grille) {
    const float taille = std::min(
        tailleCelluleMax,
        std::min(largeurMaxFenetre / static_cast<float>(grille.obtenirColonnes()),
                 hauteurMaxFenetre / static_cast<float>(grille.obtenirLignes())));

    // Eviter que les cellules deviennent trop petites.
    return std::max(tailleCelluleMin, taille);
}

void Application::lancer() {
    while (fenetre->isOpen()) {
        // Gestion des evenements.
        while (const std::optional evenement = fenetre->pollEvent()) {
            if (evenement->is<sf::Event::Closed>()) {
                fenetre->close();
            }
            entrees->gerer(*evenement);
        }

        // Evolution de la simulation.
        const EtatSimulation& etat = entrees->obtenirEtat();

        if (!etat.enPause &&
            horlogeSimulation.getElapsedTime().asSeconds() >= etat.delai) {
            jeu->genererSuivante(etat.parallele);
            horlogeSimulation.restart();
        }

        // Affichage.
        afficheur->afficher(*fenetre, jeu->obtenirGrille());
    }
}
