# Jeu de la Vie — Projet C++ POO

## 1. Présentation du projet

Le Jeu de la Vie (*Game of Life*) est un automate cellulaire imaginé par le mathématicien britannique John Horton Conway en 1970.

Il s'agit d'un jeu sans joueur : son évolution dépend uniquement de son état initial et de règles mathématiques simples.

Le monde est représenté par une grille bidimensionnelle composée de cellules. Chaque cellule possède deux états possibles :

- **Vivante** : représentée par `1`.
- **Morte** : représentée par `0`.

À chaque génération, les cellules évoluent simultanément en fonction de leur état actuel et du nombre de cellules vivantes parmi leurs huit voisines.

### Objectifs du projet

- Mettre en pratique les concepts de la programmation orientée objet en C++.
- Utiliser l'héritage et le polymorphisme.
- Concevoir une architecture modulaire et évolutive.
- Séparer la logique métier de l'interface graphique.
- Charger une grille depuis un fichier.
- Explorer des fonctionnalités avancées : grille torique, obstacles, motifs prédéfinis, parallélisation.

## 2. Règles du Jeu de la Vie

Chaque cellule possède huit voisines potentielles : horizontalement, verticalement et diagonalement.

| Situation | Résultat |
|---|---|
| Une cellule vivante possède moins de 2 voisines vivantes | Elle meurt par isolement. |
| Une cellule vivante possède 2 ou 3 voisines vivantes | Elle survit. |
| Une cellule vivante possède plus de 3 voisines vivantes | Elle meurt par surpopulation. |
| Une cellule morte possède exactement 3 voisines vivantes | Elle devient vivante par reproduction. |
| Une cellule morte possède un autre nombre de voisines vivantes | Elle reste morte. |

Toutes les cellules sont mises à jour simultanément à chaque génération.

## 3. Technologies utilisées

| Technologie | Utilisation |
|---|---|
| C++17 | Langage de programmation |
| STL | Conteneurs, pointeurs intelligents, threads (`std::async`) |
| SFML 3.0.2 | Interface graphique |
| G++ et Make | Compilation |
| pthread | Support du calcul parallèle |
| Git / GitHub | Gestion de versions et collaboration |
| Ubuntu sous WSL | Environnement de développement |

## 4. Architecture du projet

Le projet est découpé en dossiers, chacun avec une responsabilité précise. Le dossier `coeur/` contient toute la logique du jeu et **ne dépend pas de SFML**.

```text
Projet-POO_GRP3/
├── main.cpp
├── Application.hpp
├── Application.cpp
├── Makefile
├── coeur/
│   ├── EtatCellule.hpp / .cpp
│   ├── Cellule.hpp / .cpp
│   ├── Grille.hpp / .cpp
│   └── Jeu.hpp / .cpp
├── regles/
│   ├── IRegle.hpp
│   └── RegleVie.hpp / .cpp
├── fichiers/
│   └── ChargeurGrille.hpp / .cpp
├── motifs/
│   ├── Motif.hpp
│   ├── MotifForme.hpp / .cpp
│   ├── MotifClignotant.hpp
│   ├── MotifPlaneur.hpp
│   ├── MotifCrapaud.hpp
│   └── MotifAleatoire.hpp / .cpp
├── affichage/
│   ├── AfficheurGrille.hpp / .cpp
│   ├── GestionnaireEntrees.hpp / .cpp
│   └── EtatSimulation.hpp
├── data/
│   └── grille.txt
├── docs/
│   └── diagrammes UML et schémas
└── README.md
```

### Description des composants

**Point d'entrée**

- `main.cpp` : initialise le hasard, crée l'`Application` avec le fichier `data/grille.txt`, la lance et affiche les erreurs éventuelles.
- `Application` : chef d'orchestre. Elle charge la grille, crée le jeu, la fenêtre, l'afficheur et le gestionnaire d'entrées, puis exécute la boucle principale.

**`coeur/` : logique du jeu**

- `EtatCellule` : classe abstraite qui définit l'interface des états d'une cellule (`estVivante()`). `EtatVivant` et `EtatMort` en héritent.
- `Cellule` : une case de la grille. Elle délègue son comportement à son état et peut être un obstacle.
- `Grille` : tableau de cellules. Elle compte les voisines vivantes (avec ou sans mode torique), se vide et se compare à une autre grille.
- `Jeu` : possède la grille et la règle, et calcule la génération suivante (en séquentiel ou en parallèle).

**`regles/` : règles d'évolution**

- `IRegle` : interface commune des règles (`calculerEtatSuivant`).
- `RegleVie` : règles classiques de Conway.

**`fichiers/`**

- `ChargeurGrille` : lit le fichier de grille et vérifie son format.

**`motifs/` : motifs placés au clavier**

- `Motif` : interface (`appliquer`).
- `MotifForme` : classe abstraite qui place une liste de cellules au centre de la grille. Les classes `MotifClignotant`, `MotifPlaneur` et `MotifCrapaud` ne fournissent que la liste des cellules.
- `MotifAleatoire` : remplit la grille au hasard.

**`affichage/` : interface graphique SFML**

- `AfficheurGrille` : dessine la grille (cellules vivantes en noir, obstacles en rouge).
- `GestionnaireEntrees` : traduit le clavier et la souris en actions sur le jeu.
- `EtatSimulation` : délai entre deux générations, pause et mode parallèle.

## 5. Concepts de programmation orientée objet

### Encapsulation

Chaque classe possède ses propres attributs et méthodes. Les données internes sont privées et accessibles à travers des interfaces publiques.

### Héritage

- `EtatCellule` → `EtatVivant`, `EtatMort`
- `IRegle` → `RegleVie`
- `Motif` → `MotifForme` → `MotifClignotant`, `MotifPlaneur`, `MotifCrapaud`
- `Motif` → `MotifAleatoire`

### Polymorphisme

Les états, les règles et les motifs sont manipulés à travers leur interface commune. La méthode virtuelle `estVivante()` détermine le comportement de chaque état, et `calculerEtatSuivant()` celui de chaque règle. Cela sépare le moteur de simulation de la règle appliquée.

### Composition et agrégation

- `Application` possède le `Jeu`, l'`AfficheurGrille` et le `GestionnaireEntrees`.
- `Jeu` possède une `Grille` et utilise une règle (`IRegle`).
- `Grille` contient des `Cellule`, et chaque `Cellule` s'appuie sur un `EtatCellule`.

### Patrons de conception utilisés

- **State** : `Cellule` et `EtatCellule`.
- **Strategy** : `Jeu` et `IRegle`.
- **Template Method** : `MotifForme` fixe le placement, les classes filles fournissent les cellules.

### Principes SOLID

- **S** : une classe, une responsabilité (lire, calculer, dessiner, gérer les entrées).
- **O** : une nouvelle règle, un nouvel état ou un nouveau motif s'ajoutent par une nouvelle classe, sans modifier l'existant.
- **L** : toute classe fille peut remplacer sa classe mère.
- **I** : interfaces minimales (`Motif` et `IRegle` n'ont qu'une méthode).
- **D** : `Jeu` dépend de `IRegle`, pas de `RegleVie`.

## 6. Fonctionnalités principales

### 6.1 Chargement d'une grille

Le programme lit le fichier `data/grille.txt`. Il commence par les dimensions de la grille (lignes puis colonnes), suivies de l'état de chaque cellule :

```text
5 5
0 0 0 0 0
0 0 1 0 0
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
```

- `0` : cellule morte.
- `1` : cellule vivante.

Une erreur claire est affichée si le fichier est introuvable, si les dimensions sont invalides ou si une valeur n'est ni `0` ni `1`.

### 6.2 Simulation graphique

La simulation démarre au lancement du programme. À chaque tour de la boucle :

1. les événements clavier et souris sont traités ;
2. si le programme n'est pas en pause et que le délai est écoulé, la génération suivante est calculée ;
3. la grille est redessinée.

La taille des cellules s'adapte automatiquement à la taille de la grille (entre 2 et 10 pixels, dans une fenêtre d'au plus 1200 × 800 pixels).

## 7. Fonctionnalités avancées

### 7.1 Grille torique

La grille peut fonctionner en mode torique : les bords opposés sont connectés, donc une cellule située sur un bord considère les cellules de l'autre côté comme ses voisines.

### 7.2 Obstacles

Certaines cellules peuvent être définies comme des obstacles. Un obstacle :

- ne peut pas devenir vivant ;
- n'est pas compté comme une cellule vivante ;
- reste présent pendant les générations successives, et n'est pas supprimé par « vider la grille ».

### 7.3 Motifs prédéfinis

- **Clignotant** (*Blinker*) : oscillateur de période 2.
- **Planeur** (*Glider*) : motif qui se déplace en diagonale.
- **Crapaud** (*Toad*) : oscillateur de période 2.

Un motif est placé au centre de la grille, et seulement s'il y tient entièrement.

### 7.4 Génération aléatoire

La grille peut être remplie au hasard (chaque cellule a une chance sur deux d'être vivante). Les obstacles ne sont pas modifiés.

### 7.5 Exécution parallèle

Le calcul d'une génération peut être réparti entre plusieurs threads (`std::async`) : les lignes de la grille sont découpées en blocs, chacun calculé par une tâche. Chaque tâche écrit dans ses propres lignes d'un tableau temporaire et ne fait que lire l'ancienne grille, donc aucun verrou n'est nécessaire. Le résultat est identique à celui du mode séquentiel. Le gain de performance se voit surtout sur les grandes grilles.

## 8. Commandes clavier et souris

| Touche / Action | Fonction |
|---|---|
| `Espace` | Mettre en pause / reprendre |
| `+` ou `=` | Accélérer (délai minimal : 0,05 s) |
| `-` | Ralentir (délai maximal : 2 s) |
| `1` | Placer un clignotant |
| `2` | Placer un planeur |
| `3` | Placer un crapaud |
| `R` | Générer une grille aléatoire |
| `C` | Vider la grille |
| `T` | Activer / désactiver le mode torique |
| `P` | Activer / désactiver le calcul parallèle |
| Clic gauche | Allumer / éteindre une cellule |
| Clic droit | Ajouter / retirer un obstacle |

Les obstacles se manipulent directement avec le clic droit. Il n'y a pas de touche dédiée à un « mode obstacle ».

## 9. Installation et configuration sous Ubuntu / WSL

### Prérequis

- C++17 ou une version supérieure
- G++ et Make
- SFML 3 (version utilisée : 3.0.2)
- pthread

### Installation

```bash
sudo apt update
sudo apt install build-essential libsfml-dev
```

Vérifications :

```bash
g++ --version
pkg-config --modversion sfml-graphics
```

## 10. Compilation et exécution

Toutes les commandes se lancent depuis la **racine du projet**, car le chemin `data/grille.txt` est relatif à ce dossier.

### Avec le Makefile

```bash
make
./main
```

Le Makefile compile automatiquement tous les fichiers `.cpp` du projet. Pour repartir de zéro :

```bash
make clean
make
```

Si `make` répond « Nothing to be done », supprimez l'exécutable (`rm -f main`) puis relancez `make`.

### Sans Makefile

```bash
g++ -I. -std=c++17 -Wall -Wextra -pthread $(find . -name '*.cpp') -o main -lsfml-graphics -lsfml-window -lsfml-system
./main
```

## 11. Tests

Cette version ne contient pas encore de tests automatisés. La vérification a été faite manuellement avec l'interface graphique (oscillation du clignotant, déplacement du planeur, mode torique, obstacles, résultat identique en séquentiel et en parallèle).

Les tests unitaires font partie des améliorations prévues : ils devront vérifier l'état de la grille après un nombre donné d'itérations, par rapport à une grille attendue.

## 12. Documentation UML

Les diagrammes sont dans le dossier `docs/` (images `.png` et code Mermaid `.mmd`).

### Diagramme de classes

![Diagramme de classes](docs/diagramme_classes.png)

### Diagramme de séquence

![Diagramme de séquence](docs/diagramme_sequence.png)

### Diagramme d'activité

![Diagramme d'activité](docs/diagramme_activite.png)

### Schémas explicatifs

![Boucle principale](docs/schema_boucle.png)

![Structure du code](docs/schema_code.png)

## 13. Améliorations possibles

- Mode console : lecture du fichier passé en argument et écriture de chaque génération dans un dossier `<nom_du_fichier>_out`.
- Tests unitaires vérifiant la grille après *n* itérations.
- Arrêt automatique lorsque la grille n'évolue plus (`Jeu::genererSuivante` renvoie déjà un booléen indiquant si la grille a changé).
- Ajouter de nouvelles règles d'évolution (par exemple HighLife) en implémentant `IRegle`.
- Importer et exporter des motifs, sauvegarder et reprendre une simulation.
- Ajouter des statistiques sur les générations.
- Mesurer le gain du calcul parallèle sur de grandes grilles.

## 14. Conclusion

Ce projet constitue une mise en pratique des principes de la programmation orientée objet en C++.

Au-delà de l'implémentation du Jeu de la Vie, il permet d'aborder des problématiques importantes du développement logiciel : modularité, abstraction, polymorphisme, séparation de la logique et de l'interface, gestion des fichiers, interface graphique et optimisation des performances.

L'architecture adoptée permet de faire évoluer le moteur de simulation indépendamment de son interface utilisateur.

## 15. Équipe projet

Equipe N°3
- Ahmadou
- Blaise
- Eliot
Groupe : GRP3

Technologies principales : C++17, STL, SFML 3.0.2 et Git.
