#include "GestionnaireEntrees.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>

#include "../motifs/MotifClignotant.hpp"
#include "../motifs/MotifPlaneur.hpp"
#include "../motifs/MotifAleatoire.hpp"
#include "../motifs/MotifCrapaud.hpp"

GestionnaireEntrees::GestionnaireEntrees(Jeu& jeu, float tailleCellule)
    : jeu(jeu), tailleCellule(tailleCellule) {
    enregistrerMotif(sf::Keyboard::Key::Num1, std::make_unique<MotifClignotant>());
    enregistrerMotif(sf::Keyboard::Key::Num2, std::make_unique<MotifPlaneur>());
    enregistrerMotif(sf::Keyboard::Key::Num3, std::make_unique<MotifCrapaud>());
    enregistrerMotif(sf::Keyboard::Key::R, std::make_unique<MotifAleatoire>());
}

void GestionnaireEntrees::enregistrerMotif(sf::Keyboard::Key touche, std::unique_ptr<Motif> motif) {
    motifs[touche] = std::move(motif);
}

void GestionnaireEntrees::gerer(const sf::Event& evenement) {
    if (const auto* evenementTouche = evenement.getIf<sf::Event::KeyPressed>()) {
        gererTouche(*evenementTouche);
    }

    if (const auto* evenementSouris = evenement.getIf<sf::Event::MouseButtonPressed>()) {
        gererSouris(*evenementSouris);
    }
}

void GestionnaireEntrees::gererTouche(const sf::Event::KeyPressed& evenementTouche) {
    switch (evenementTouche.code) {
        // Espace : pause / reprise.
        case sf::Keyboard::Key::Space:
            etat.enPause = !etat.enPause;
            break;

        // + : accelerer.
        case sf::Keyboard::Key::Add:
        case sf::Keyboard::Key::Equal:
            etat.delai = std::max(0.05f, etat.delai - 0.05f);
            break;

        // - : ralentir.
        case sf::Keyboard::Key::Subtract:
        case sf::Keyboard::Key::Hyphen:
            etat.delai = std::min(2.0f, etat.delai + 0.05f);
            break;

        // C : vider la grille.
        case sf::Keyboard::Key::C:
            jeu.obtenirGrille().vider();
            break;

        // T : activer / desactiver le mode torique.
        case sf::Keyboard::Key::T:
            jeu.obtenirGrille().definirTorique(!jeu.obtenirGrille().estTorique());
            break;

        // P : activer / desactiver le parallelisme.
        case sf::Keyboard::Key::P:
            etat.parallele = !etat.parallele;
            break;

        // Autres touches : motif associe (1, 2, 3, R), s'il existe.
        default: {
            const auto motif = motifs.find(evenementTouche.code);
            if (motif != motifs.end()) {
                motif->second->appliquer(jeu.obtenirGrille());
            }
            break;
        }
    }
}

void GestionnaireEntrees::gererSouris(const sf::Event::MouseButtonPressed& evenementSouris) {
    const int colonne = static_cast<int>(evenementSouris.position.x / tailleCellule);
    const int ligne = static_cast<int>(evenementSouris.position.y / tailleCellule);

    if (ligne < 0 || colonne < 0 ||
        ligne >= static_cast<int>(jeu.obtenirGrille().obtenirLignes()) ||
        colonne >= static_cast<int>(jeu.obtenirGrille().obtenirColonnes())) {
        return;
    }

    Cellule& cellule = jeu.obtenirGrille().obtenirCellule(static_cast<std::size_t>(ligne),
                                   static_cast<std::size_t>(colonne));

    // Clic gauche : activer ou desactiver une cellule.
    if (evenementSouris.button == sf::Mouse::Button::Left) {
        if (!cellule.estObstacle()) {
            cellule.definirVivante(!cellule.estVivante());
        }
    }
    // Clic droit : ajouter ou retirer un obstacle.
    else if (evenementSouris.button == sf::Mouse::Button::Right) {
        cellule.definirObstacle(!cellule.estObstacle());
    }
}
