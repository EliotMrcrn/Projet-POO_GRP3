# Jeu de la vie de Conway

## Présentation

Ce projet consiste à développer une simulation du Jeu de la vie
de Conway en langage C++ en utilisant les principes de la
programmation orientée objet.

Le Jeu de la vie est un automate cellulaire dans lequel chaque
cellule peut être vivante ou morte.

L'évolution de chaque cellule dépend de l'état de ses huit voisines.

## Technologies utilisées

- C++
- STL
- SFML pour l'interface graphique
- Git et GitHub

## Architecture

Le projet est organisé en plusieurs parties :

- include/core : déclarations des classes principales.
- include/rules : déclarations des règles.
- src/core : implémentations des classes principales.
- src/rules : implémentation des règles du jeu.
- tests : tests du fonctionnement du moteur.
- data : fichiers contenant les grilles initiales.
- docs : documentation et diagrammes UML.

## Fonctionnalités

- Gestion des cellules vivantes et mortes.
- Gestion d'une grille à deux dimensions.
- Application des règles de Conway.
- Simulation de plusieurs générations.
- Détection de la stabilité.
- Lecture d'une grille depuis un fichier.
- Enregistrement des générations.
- Affichage console.
- Interface graphique SFML.

## Compilation en mode console

Depuis le dossier racine :

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp -o JeuDeLaVie.exe