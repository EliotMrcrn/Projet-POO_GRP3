# 🎮 Jeu de la Vie — Projet C++ POO
<<<<<<< HEAD

## 1. Présentation du projet

Le **Jeu de la Vie (Game of Life)** est un automate cellulaire imaginé par le mathématicien britannique John Horton Conway en 1970.

Il s'agit d'un jeu sans joueur : son évolution dépend uniquement de son état initial et de règles mathématiques simples.

Le monde est représenté par une grille bidimensionnelle composée de cellules. Chaque cellule possède deux états possibles :

- **Vivante** : représentée par `1`.
- **Morte** : représentée par `0`.

À chaque génération, les cellules évoluent simultanément en fonction de leur état actuel et du nombre de cellules vivantes parmi leurs huit voisines.

### Objectifs du projet

Ce projet a pour objectifs de :

=======
 
## 1. Présentation du projet
 
Le **Jeu de la Vie (Game of Life)** est un automate cellulaire imaginé par le mathématicien britannique John Horton Conway en 1970.
 
Il s'agit d'un jeu sans joueur : son évolution dépend uniquement de son état initial et de règles mathématiques simples.
 
Le monde est représenté par une grille bidimensionnelle composée de cellules. Chaque cellule possède deux états possibles :
 
- **Vivante** : représentée par `1`.
- **Morte** : représentée par `0`.
 
À chaque génération, les cellules évoluent simultanément en fonction de leur état actuel et du nombre de cellules vivantes parmi leurs huit voisines.
 
### Objectifs du projet
 
Ce projet a pour objectifs de :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
- Mettre en pratique les concepts de la programmation orientée objet en C++.
- Utiliser l'héritage et le polymorphisme.
- Concevoir une architecture modulaire et évolutive.
- Séparer la logique métier de l'interface graphique.
- Manipuler les fichiers pour charger et sauvegarder des grilles.
- Implémenter des tests unitaires.
- Explorer des fonctionnalités avancées comme la parallélisation.
<<<<<<< HEAD

---

## 2. Règles du Jeu de la Vie

Chaque cellule possède huit voisines potentielles : horizontalement, verticalement et diagonalement.

Les règles d'évolution sont les suivantes :

=======
 
---
 
## 2. Règles du Jeu de la Vie
 
Chaque cellule possède huit voisines potentielles : horizontalement, verticalement et diagonalement.
 
Les règles d'évolution sont les suivantes :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
| Situation | Résultat |
|---|---|
| Une cellule vivante possède moins de 2 voisines vivantes | Elle meurt par isolement. |
| Une cellule vivante possède 2 ou 3 voisines vivantes | Elle survit. |
| Une cellule vivante possède plus de 3 voisines vivantes | Elle meurt par surpopulation. |
| Une cellule morte possède exactement 3 voisines vivantes | Elle devient vivante par reproduction. |
| Une cellule morte possède un autre nombre de voisines vivantes | Elle reste morte. |
<<<<<<< HEAD

Toutes les cellules sont mises à jour simultanément à chaque génération.

---

## 3. Technologies utilisées

=======
 
Toutes les cellules sont mises à jour simultanément à chaque génération.
 
---
 
## 3. Technologies utilisées
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
| Technologie | Utilisation |
|---|---|
| C++17 | Langage de programmation |
| STL | Conteneurs, mémoire dynamique et algorithmes |
| SFML 2 | Interface graphique |
| CMake / g++ | Compilation et gestion du projet |
| Git / GitHub | Gestion de versions et collaboration |
| Ubuntu | Environnement de développement |
<<<<<<< HEAD

---

## 4. Architecture du projet

Le projet adopte une architecture modulaire afin de séparer les responsabilités et de faciliter la maintenance.

=======
 
---
 
## 4. Architecture du projet
 
Le projet adopte une architecture modulaire afin de séparer les responsabilités et de faciliter la maintenance.
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
```text
Projet-POO_GRP3/
│
├── include/
│   ├── core/
│   │   ├── Cell.hpp
│   │   ├── CellState.hpp
│   │   ├── Grid.hpp
│   │   └── Game.hpp
│   │
│   └── rules/
│       ├── IRule.hpp
│       └── LifeRule.hpp
│
├── src/
│   ├── core/
│   │   ├── Cell.cpp
│   │   ├── CellState.cpp
│   │   ├── Grid.cpp
│   │   └── Game.cpp
│   │
│   └── rules/
│       └── LifeRule.cpp
│
├── tests/
│   └── test_game.cpp
│
├── data/
│   └── grille.txt
│
├── docs/
│   └── UML.md
│
├── main.cpp
├── gui_main.cpp
└── README.md
```
<<<<<<< HEAD

### Description des composants

#### Dossier `include/`

Contient les fichiers d'en-tête qui déclarent les classes et leurs interfaces.

**Core :**

=======
 
### Description des composants
 
#### Dossier `include/`
 
Contient les fichiers d'en-tête qui déclarent les classes et leurs interfaces.
 
**Core :**
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
- `Cell.hpp` : représente une cellule de la grille.
- `CellState.hpp` : définit les différents états d'une cellule.
- `Grid.hpp` : représente la grille et gère les cellules.
- `Game.hpp` : gère le déroulement de la simulation.
<<<<<<< HEAD

**Rules :**

- `IRule.hpp` : définit l'interface commune des règles d'évolution.
- `LifeRule.hpp` : implémente les règles classiques du Jeu de la Vie.

#### Dossier `src/`

Contient les implémentations des classes déclarées dans `include/`.

#### Dossier `tests/`

Contient les tests permettant de vérifier le bon fonctionnement du moteur de simulation.

#### Dossier `data/`

Contient les fichiers de données utilisés pour initialiser les grilles.

#### Dossier `docs/`

Contient la documentation technique et les diagrammes UML.

#### Fichiers principaux

- `main.cpp` : point d'entrée de la version console.
- `gui_main.cpp` : point d'entrée de la version graphique SFML.

---

## 5. Concepts de programmation orientée objet

Le projet met en œuvre plusieurs principes fondamentaux de la programmation orientée objet.

### Encapsulation

Chaque classe possède ses propres attributs et méthodes. Les données internes sont protégées et accessibles à travers des interfaces publiques.

### Héritage

La classe abstraite `CellState` définit une interface commune aux états possibles d'une cellule.

Deux classes concrètes en héritent :

- `AliveState`
- `DeadState`

### Polymorphisme

Les états sont manipulés à travers une interface commune. La méthode virtuelle `isAlive()` permet de déterminer le comportement de chaque état.

Les règles d'évolution utilisent également une interface abstraite `IRule`, ce qui permet de séparer le moteur de simulation de la règle appliquée.

### Composition

La classe `Game` possède une grille et une règle d'évolution.

La grille contient elle-même des cellules.

---

## 6. Fonctionnalités principales

### 6.1 Simulation en mode console

Le programme permet de :

=======
 
**Rules :**
 
- `IRule.hpp` : définit l'interface commune des règles d'évolution.
- `LifeRule.hpp` : implémente les règles classiques du Jeu de la Vie.
 
#### Dossier `src/`
 
Contient les implémentations des classes déclarées dans `include/`.
 
#### Dossier `tests/`
 
Contient les tests permettant de vérifier le bon fonctionnement du moteur de simulation.
 
#### Dossier `data/`
 
Contient les fichiers de données utilisés pour initialiser les grilles.
 
#### Dossier `docs/`
 
Contient la documentation technique et les diagrammes UML.
 
#### Fichiers principaux
 
- `main.cpp` : point d'entrée de la version console.
- `gui_main.cpp` : point d'entrée de la version graphique SFML.
 
---
 
## 5. Concepts de programmation orientée objet
 
Le projet met en œuvre plusieurs principes fondamentaux de la programmation orientée objet.
 
### Encapsulation
 
Chaque classe possède ses propres attributs et méthodes. Les données internes sont protégées et accessibles à travers des interfaces publiques.
 
### Héritage
 
La classe abstraite `CellState` définit une interface commune aux états possibles d'une cellule.
 
Deux classes concrètes en héritent :
 
- `AliveState`
- `DeadState`
 
### Polymorphisme
 
Les états sont manipulés à travers une interface commune. La méthode virtuelle `isAlive()` permet de déterminer le comportement de chaque état.
 
Les règles d'évolution utilisent également une interface abstraite `IRule`, ce qui permet de séparer le moteur de simulation de la règle appliquée.
 
### Composition
 
La classe `Game` possède une grille et une règle d'évolution.
 
La grille contient elle-même des cellules.
 
---
 
## 6. Fonctionnalités principales
 
### 6.1 Simulation en mode console
 
Le programme permet de :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
- Charger une grille depuis un fichier.
- Afficher la génération initiale.
- Calculer les générations successives.
- Détecter une grille stable.
- Arrêter la simulation après un nombre maximal de générations.
- Enregistrer les résultats dans des fichiers.
<<<<<<< HEAD

### 6.2 Chargement d'une grille

Le fichier d'entrée commence par les dimensions de la grille :

=======
 
### 6.2 Chargement d'une grille
 
Le fichier d'entrée commence par les dimensions de la grille :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
```text
5 5
0 0 0 0 0
0 0 1 0 0
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
```
<<<<<<< HEAD

La première ligne représente le nombre de lignes et de colonnes.

Les lignes suivantes représentent l'état initial des cellules.

- `0` : cellule morte.
- `1` : cellule vivante.

### 6.3 Sauvegarde des générations

Les générations sont enregistrées automatiquement dans un dossier de sortie associé au fichier d'entrée.

Exemple :

=======
 
La première ligne représente le nombre de lignes et de colonnes.
 
Les lignes suivantes représentent l'état initial des cellules.
 
- `0` : cellule morte.
- `1` : cellule vivante.
 
### 6.3 Sauvegarde des générations
 
Les générations sont enregistrées automatiquement dans un dossier de sortie associé au fichier d'entrée.
 
Exemple :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
```text
data/grille.txt_out/
├── generation_0.txt
├── generation_1.txt
├── generation_2.txt
└── ...
```
<<<<<<< HEAD

Chaque fichier contient les dimensions et l'état de la grille à la génération correspondante.

---

## 7. Fonctionnalités avancées

Le projet intègre plusieurs extensions permettant d'enrichir le fonctionnement classique du Jeu de la Vie.

### 7.1 Grille torique

La grille peut fonctionner en mode torique.

Dans ce mode, les bords opposés de la grille sont connectés : une cellule située sur un bord peut considérer les cellules de l'autre côté comme ses voisines.

Cette fonctionnalité permet de simuler un espace sans frontières.

### 7.2 Obstacles

Certaines cellules peuvent être définies comme des obstacles.

Un obstacle :

- Ne peut pas devenir vivant.
- Ne participe pas à l'évolution comme une cellule vivante.
- Reste présent pendant les générations successives.

### 7.3 Motifs prédéfinis

L'interface graphique permet de placer différents motifs connus du Jeu de la Vie :

- **Blinker** : oscillateur de période 2.
- **Glider** : motif qui se déplace diagonalement.
- **Toad** : oscillateur de période 2.

### 7.4 Génération aléatoire

Une grille peut être initialisée avec une distribution aléatoire de cellules vivantes et mortes.

### 7.5 Exécution parallèle

Le calcul des générations peut être effectué en parallèle à l'aide de plusieurs tâches.

L'objectif est de répartir le calcul des lignes de la grille afin d'améliorer les performances sur des grilles de grande taille.

Une exécution séquentielle reste également disponible.

---

## 8. Interface graphique SFML

Une interface graphique développée avec SFML permet de visualiser l'évolution de la simulation.

Elle permet notamment de :

=======
 
Chaque fichier contient les dimensions et l'état de la grille à la génération correspondante.
 
---
 
## 7. Fonctionnalités avancées
 
Le projet intègre plusieurs extensions permettant d'enrichir le fonctionnement classique du Jeu de la Vie.
 
### 7.1 Grille torique
 
La grille peut fonctionner en mode torique.
 
Dans ce mode, les bords opposés de la grille sont connectés : une cellule située sur un bord peut considérer les cellules de l'autre côté comme ses voisines.
 
Cette fonctionnalité permet de simuler un espace sans frontières.
 
### 7.2 Obstacles
 
Certaines cellules peuvent être définies comme des obstacles.
 
Un obstacle :
 
- Ne peut pas devenir vivant.
- Ne participe pas à l'évolution comme une cellule vivante.
- Reste présent pendant les générations successives.
 
### 7.3 Motifs prédéfinis
 
L'interface graphique permet de placer différents motifs connus du Jeu de la Vie :
 
- **Blinker** : oscillateur de période 2.
- **Glider** : motif qui se déplace diagonalement.
- **Toad** : oscillateur de période 2.
 
### 7.4 Génération aléatoire
 
Une grille peut être initialisée avec une distribution aléatoire de cellules vivantes et mortes.
 
### 7.5 Exécution parallèle
 
Le calcul des générations peut être effectué en parallèle à l'aide de plusieurs tâches.
 
L'objectif est de répartir le calcul des lignes de la grille afin d'améliorer les performances sur des grilles de grande taille.
 
Une exécution séquentielle reste également disponible.
 
---
 
## 8. Interface graphique SFML
 
Une interface graphique développée avec SFML permet de visualiser l'évolution de la simulation.
 
Elle permet notamment de :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
- Visualiser les cellules vivantes et mortes.
- Démarrer et mettre en pause la simulation.
- Modifier la vitesse d'évolution.
- Ajouter ou supprimer des cellules.
- Placer des obstacles.
- Charger des motifs prédéfinis.
- Générer une grille aléatoire.
- Activer ou désactiver le mode torique.
- Activer ou désactiver l'exécution parallèle.
<<<<<<< HEAD

### Commandes clavier et souris

=======
 
### Commandes clavier et souris
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
| Touche / Action | Fonction |
|---|---|
| `ESPACE` | Mettre en pause / reprendre |
| `+` ou `=` | Accélérer la simulation |
| `-` | Ralentir la simulation |
| `1` | Placer un Blinker |
| `2` | Placer un Glider |
| `3` | Placer un Toad |
| `R` | Générer une grille aléatoire |
| `C` | Effacer les cellules vivantes |
| `T` | Activer / désactiver le mode torique |
| `O` | Activer / désactiver le mode obstacle |
| `P` | Activer / désactiver le calcul parallèle |
| Clic gauche | Modifier l'état vivant / mort d'une cellule |
| Clic droit | Ajouter / supprimer un obstacle |
<<<<<<< HEAD

---

## 9. Installation et configuration sous Ubuntu

### Prérequis

=======
 
---
 
## 9. Installation et configuration sous Ubuntu
 
### Prérequis
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
- Ubuntu 20.04 ou supérieur.
- Compilateur G++ compatible avec C++17.
- Bibliothèques SFML 2.
- VS Code (facultatif).
<<<<<<< HEAD

### Étape 1 : Mise à jour du système

```bash
sudo apt update
```

### Étape 2 : Installation du compilateur C++

```bash
sudo apt install build-essential
```

### Étape 3 : Installation de SFML

```bash
sudo apt install libsfml-dev pkg-config
```

### Étape 4 : Vérification des installations

Vérifier G++ :

```bash
g++ --version
```

Vérifier SFML :

```bash
pkg-config --modversion sfml-graphics
```

---

## 10. Compilation et exécution

Toutes les commandes suivantes doivent être exécutées depuis la racine du projet `Projet-POO_GRP3`.

### 10.1 Compilation de la version console

```bash
g++ -std=c++17 -Wall -Wextra -pthread -Iinclude main.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp -o JeuDeLaVie
```

Exécution :

```bash
./JeuDeLaVie
```

Pour sélectionner un autre fichier d'entrée et définir le nombre maximal de générations :

```bash
./JeuDeLaVie data/grille.txt 50
```

### 10.2 Compilation des tests

```bash
g++ -std=c++17 -Wall -Wextra -pthread -Iinclude tests/test_game.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp -o tests
```

Exécution :

```bash
./tests
```

### 10.3 Compilation de l'interface graphique

```bash
g++ -std=c++17 -Wall -Wextra -pthread -Iinclude gui_main.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp $(pkg-config --cflags --libs sfml-graphics sfml-window sfml-system) -o JeuDeLaVieGUI
```

Exécution :

```bash
./JeuDeLaVieGUI
```

---

## 11. Tests

Le projet comporte plusieurs tests permettant de vérifier les comportements essentiels du moteur.

=======
 
### Étape 1 : Mise à jour du système
 
```bash
sudo apt update
```
 
### Étape 2 : Installation du compilateur C++
 
```bash
sudo apt install build-essential
```
 
### Étape 3 : Installation de SFML
 
```bash
sudo apt install libsfml-dev pkg-config
```
 
### Étape 4 : Vérification des installations
 
Vérifier G++ :
 
```bash
g++ --version
```
 
Vérifier SFML :
 
```bash
pkg-config --modversion sfml-graphics
```
 
---
 
## 10. Compilation et exécution
 
Toutes les commandes suivantes doivent être exécutées depuis la racine du projet `Projet-POO_GRP3`.
 
### 10.1 Compilation de la version console
 
```bash
g++ -std=c++17 -Wall -Wextra -pthread -Iinclude main.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp -o JeuDeLaVie
```
 
Exécution :
 
```bash
./JeuDeLaVie
```
 
Pour sélectionner un autre fichier d'entrée et définir le nombre maximal de générations :
 
```bash
./JeuDeLaVie data/grille.txt 50
```
 
### 10.2 Compilation des tests
 
```bash
g++ -std=c++17 -Wall -Wextra -pthread -Iinclude tests/test_game.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp -o tests
```
 
Exécution :
 
```bash
./tests
```
 
### 10.3 Compilation de l'interface graphique
 
```bash
g++ -std=c++17 -Wall -Wextra -pthread -Iinclude gui_main.cpp src/core/Cell.cpp src/core/CellState.cpp src/core/Grid.cpp src/core/Game.cpp src/rules/LifeRule.cpp $(pkg-config --cflags --libs sfml-graphics sfml-window sfml-system) -o JeuDeLaVieGUI
```
 
Exécution :
 
```bash
./JeuDeLaVieGUI
```
 
---
 
## 11. Tests
 
Le projet comporte plusieurs tests permettant de vérifier les comportements essentiels du moteur.
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
| Test | Objectif |
|---|---|
| Test Blinker | Vérifier l'évolution d'un motif oscillant. |
| Test grille stable | Vérifier qu'une grille vide reste stable. |
| Test grille torique | Vérifier le comptage des voisins avec les bords connectés. |
| Test obstacle | Vérifier qu'un obstacle reste inchangé. |
| Test exécution parallèle | Comparer les résultats séquentiels et parallèles. |
<<<<<<< HEAD

L'exécution des tests doit permettre de vérifier que les deux modes de calcul produisent les mêmes résultats.

---

## 12. Documentation UML

Les diagrammes UML du projet sont disponibles dans le dossier `docs/`.

Ils comprennent :

- Le diagramme de classes : représentation des classes et de leurs relations.
- Le diagramme de séquence : déroulement d'une génération.
- Le diagramme d'activité : enchaînement des étapes de la simulation.

---

## 13. Améliorations possibles

Plusieurs pistes d'amélioration peuvent être envisagées :

=======
 
L'exécution des tests doit permettre de vérifier que les deux modes de calcul produisent les mêmes résultats.
 
---
 
## 12. Documentation UML
 
Les diagrammes UML du projet sont disponibles dans le dossier `docs/`.
 
Ils comprennent :
 
- Le diagramme de classes : représentation des classes et de leurs relations.
- Le diagramme de séquence : déroulement d'une génération.
- Le diagramme d'activité : enchaînement des étapes de la simulation.
 
---
 
## 13. Améliorations possibles
 
Plusieurs pistes d'amélioration peuvent être envisagées :
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
- Ajouter de nouveaux types de règles d'évolution.
- Permettre l'importation et l'exportation de motifs.
- Améliorer l'ergonomie de l'interface graphique.
- Optimiser les calculs pour les grandes grilles.
- Ajouter des statistiques sur les générations.
- Permettre la sauvegarde et la reprise d'une simulation.
- Ajouter davantage de tests automatisés.
<<<<<<< HEAD

---

## 14. Conclusion

Ce projet constitue une mise en pratique des principes de la programmation orientée objet en C++.

Au-delà de l'implémentation du Jeu de la Vie, il permet d'aborder des problématiques importantes du développement logiciel : modularité, abstraction, polymorphisme, tests, gestion des fichiers, interface graphique et optimisation des performances.

L'architecture adoptée permet également de faire évoluer le moteur de simulation indépendamment de son interface utilisateur.

---

## 15. Équipe projet

**Projet réalisé dans le cadre de la formation CESI.**

**Groupe :** GRP3

=======
 
---
 
## 14. Conclusion
 
Ce projet constitue une mise en pratique des principes de la programmation orientée objet en C++.
 
Au-delà de l'implémentation du Jeu de la Vie, il permet d'aborder des problématiques importantes du développement logiciel : modularité, abstraction, polymorphisme, tests, gestion des fichiers, interface graphique et optimisation des performances.
 
L'architecture adoptée permet également de faire évoluer le moteur de simulation indépendamment de son interface utilisateur.
 
---
 
## 15. Équipe projet
 
**Projet réalisé dans le cadre de la formation CESI.**
 
**Groupe :** GRP3
 
>>>>>>> 76635e6ee2c06889201da86cd42236d15b1cf2eb
**Technologies principales :** C++17, STL, SFML 2 et Git.