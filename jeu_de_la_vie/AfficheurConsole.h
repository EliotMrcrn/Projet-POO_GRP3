#pragma once

#include <string>

#include "Afficheur.h"

// Ecrit chaque iteration dans un fichier du dossier de sortie.
class AfficheurConsole : public Afficheur {
public:
    explicit AfficheurConsole(const std::string& dossierSortie);
    void afficher(const Grille& grille, int iteration) override;

private:
    std::string dossierSortie;
};
