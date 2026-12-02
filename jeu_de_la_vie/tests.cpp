#include "tests.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Jeu.h"
#include "RegleConway.h"

namespace {

// Construit une grille a partir d'un motif : '1' = vivante, autre = morte.
Grille creerGrille(const std::vector<std::string>& motif) {
    const int lignes = static_cast<int>(motif.size());
    const int colonnes = static_cast<int>(motif[0].size());
    Grille grille(lignes, colonnes);
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            if (motif[l][c] == '1') {
                grille.definirEtat(l, c, std::make_unique<EtatVivant>());
            }
        }
    }
    return grille;
}

bool verifier(const std::string& nom, bool resultat) {
    std::cout << (resultat ? "[OK]   " : "[ECHEC] ") << nom << '\n';
    return resultat;
}

}  // namespace

bool testerGrille(Grille initiale, const Grille& attendue, int n) {
    Jeu jeu(std::move(initiale), std::make_unique<RegleConway>());
    for (int i = 0; i < n; ++i) {
        if (!jeu.avancer()) {
            break;  // grille stable : les iterations suivantes ne changent rien
        }
    }
    return jeu.obtenirGrille().estEgale(attendue);
}

int lancerTests() {
    bool toutOk = true;

    const std::vector<std::string> clignotantVertical = {
        "00000",
        "00100",
        "00100",
        "00100",
        "00000"};
    const std::vector<std::string> clignotantHorizontal = {
        "00000",
        "00000",
        "01110",
        "00000",
        "00000"};
    toutOk &= verifier("clignotant apres 1 iteration",
                       testerGrille(creerGrille(clignotantVertical),
                                    creerGrille(clignotantHorizontal), 1));
    toutOk &= verifier("clignotant apres 2 iterations",
                       testerGrille(creerGrille(clignotantVertical),
                                    creerGrille(clignotantVertical), 2));

    const std::vector<std::string> bloc = {
        "0000",
        "0110",
        "0110",
        "0000"};
    toutOk &= verifier("bloc stable apres 10 iterations",
                       testerGrille(creerGrille(bloc), creerGrille(bloc), 10));

    const std::vector<std::string> planeur = {
        "010000",
        "001000",
        "111000",
        "000000",
        "000000",
        "000000"};
    const std::vector<std::string> planeurApres4 = {
        "000000",
        "001000",
        "000100",
        "011100",
        "000000",
        "000000"};
    toutOk &= verifier("planeur apres 4 iterations",
                       testerGrille(creerGrille(planeur), creerGrille(planeurApres4), 4));

    const std::vector<std::string> pointIsole = {
        "000",
        "010",
        "000"};
    const std::vector<std::string> vide = {
        "000",
        "000",
        "000"};
    toutOk &= verifier("cellule isolee meurt",
                       testerGrille(creerGrille(pointIsole), creerGrille(vide), 1));

    std::cout << (toutOk ? "Tous les tests sont passes.\n" : "Certains tests ont echoue.\n");
    return toutOk ? 0 : 1;
}
