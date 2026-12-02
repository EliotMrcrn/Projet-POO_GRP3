#include "AfficheurSFML.h"

#include <algorithm>
#include <string>

AfficheurSFML::AfficheurSFML(int lignes, int colonnes, int tailleCellule, int delaiMs)
    : fenetre(sf::VideoMode(colonnes * tailleCellule, lignes * tailleCellule),
              "Jeu de la vie"),
      tailleCellule(tailleCellule),
      delaiMs(delaiMs) {}

void AfficheurSFML::definirDelai(int ms)
{
    delaiMs = std::max(10, ms);
}

void AfficheurSFML::afficher(const Grille &grille, int iteration)
{
    sf::Event evenement;
    while (fenetre.pollEvent(evenement))
    {
        if (evenement.type == sf::Event::Closed)
        {
            fenetre.close();
            return;
        }
        if (evenement.type == sf::Event::KeyPressed)
        {
            if (evenement.key.code == sf::Keyboard::Up)
            {
                definirDelai(delaiMs - 20);
            }
            else if (evenement.key.code == sf::Keyboard::Down)
            {
                definirDelai(delaiMs + 20);
            }
        }
    }

    fenetre.setTitle("Jeu de la vie - iteration " + std::to_string(iteration) + " - delai " + std::to_string(delaiMs) + " ms");
    fenetre.clear();

    const float cote = static_cast<float>(tailleCellule) - 1.0f;
    sf::RectangleShape forme(sf::Vector2f(cote, cote));
    for (int l = 0; l < grille.obtenirLignes(); ++l)
    {
        for (int c = 0; c < grille.obtenirColonnes(); ++c)
        {
            if (grille.estVivante(l, c))
            {
                forme.setPosition(static_cast<float>(c * tailleCellule),
                                  static_cast<float>(l * tailleCellule));
                fenetre.draw(forme);
            }
        }
    }
    fenetre.display();

    sf::sleep(sf::milliseconds(delaiMs));
}