#include "coeur/Jeu.hpp"

#include <stdexcept>
#include <utility>
#include <vector>
#include <future>
#include <thread>
#include <algorithm>

Jeu::Jeu(
    const Grille& grilleInitiale,
    std::shared_ptr<const IRegle> regle
)
    : grille(grilleInitiale),
      regle(std::move(regle)) {

    if (!this->regle) {
        throw std::invalid_argument(
            "La regle du jeu est obligatoire."
        );
    }
}

const Grille& Jeu::obtenirGrille() const noexcept {
    return grille;
}

Grille& Jeu::obtenirGrille() noexcept {
    return grille;
}

bool Jeu::genererSuivante(bool parallele) {

    const std::size_t lignes = grille.obtenirLignes();
    const std::size_t colonnes = grille.obtenirColonnes();

    Grille grilleSuivante(lignes, colonnes);

    grilleSuivante.definirTorique(grille.estTorique());

    // Tableau temporaire des états futurs.
    std::vector<std::vector<int>> etatsSuivants(
        lignes,
        std::vector<int>(colonnes, 0)
    );

    auto calculerLignes = [&](std::size_t debut,
                           std::size_t fin) {

        for (std::size_t ligne = debut;
             ligne < fin;
             ++ligne) {

            for (std::size_t colonne = 0;
                 colonne < colonnes;
                 ++colonne) {

                const Cellule& cellule = grille.obtenirCellule(ligne, colonne);

                if (cellule.estObstacle()) {
                    etatsSuivants[ligne][colonne] = 0;
                    continue;
                }

                EtatVivant etatVivant;
                EtatMort etatMort;

                const EtatCellule& etatCourant =
                    cellule.estVivante()
                    ? static_cast<const EtatCellule&>(etatVivant)
                    : static_cast<const EtatCellule&>(etatMort);

                int voisines =
                    grille.compterVoisinesVivantes(ligne, colonne);

                bool etatSuivant =
                    regle->calculerEtatSuivant(
                        etatCourant,
                        voisines
                    );

                etatsSuivants[ligne][colonne] = etatSuivant ? 1 : 0;
            }
        }
    };

    if (parallele && lignes > 1) {

        unsigned int threadsMateriel =
            std::thread::hardware_concurrency();

        if (threadsMateriel == 0) {
            threadsMateriel = 2;
        }

        std::size_t nbThreads =
            std::min<std::size_t>(
                threadsMateriel,
                lignes
            );

        std::size_t lignesParThread =
            lignes / nbThreads;

        std::vector<std::future<void>> taches;

        for (std::size_t i = 0;
             i < nbThreads;
             ++i) {

            std::size_t debut =
                i * lignesParThread;

            std::size_t fin =
                (i == nbThreads - 1)
                ? lignes
                : debut + lignesParThread;

            taches.push_back(
                std::async(
                    std::launch::async,
                    calculerLignes,
                    debut,
                    fin
                )
            );
        }

        for (auto& tache : taches) {
            tache.get();
        }
    }

    else {
        calculerLignes(0, lignes);
    }

    // Construire la nouvelle grille.
    for (std::size_t ligne = 0; ligne < lignes; ++ligne) {
        for (std::size_t colonne = 0; colonne < colonnes; ++colonne) {

            if (grille.obtenirCellule(ligne, colonne).estObstacle()) {
                grilleSuivante.obtenirCellule(ligne, colonne).definirObstacle(true);
            }

            else {
                grilleSuivante.obtenirCellule(ligne, colonne).definirVivante(
                    etatsSuivants[ligne][colonne] == 1
                );
            }
        }
    }

    bool modifiee = !(grille == grilleSuivante);

    grille = std::move(grilleSuivante);

    return modifiee;
}