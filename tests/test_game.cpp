#include "core/Game.hpp"
#include "rules/LifeRule.hpp"

#include <iostream>
#include <memory>

// Test 1 : vérifier le fonctionnement du Blinker.
bool testBlinker() {
    Grid grid(5, 5);

    grid.at(2, 1).setAlive(true);
    grid.at(2, 2).setAlive(true);
    grid.at(2, 3).setAlive(true);

    auto rule = std::make_shared<LifeRule>();
    Game game(grid, rule);

    game.nextGeneration();

    return
        !game.getGrid().at(2, 1).isAlive() &&
        game.getGrid().at(1, 2).isAlive() &&
        game.getGrid().at(2, 2).isAlive() &&
        game.getGrid().at(3, 2).isAlive() &&
        !game.getGrid().at(2, 3).isAlive();
}

// Test 2 : vérifier qu'une grille vide reste stable.
bool testStableGrid() {
    Grid grid(5, 5);

    auto rule = std::make_shared<LifeRule>();
    Game game(grid, rule);

    bool changed = game.nextGeneration();

    return !changed;
}

// Test 3 : vérifier le fonctionnement d'une grille torique.
bool testToroidalGrid() {
    Grid grid(3, 3);

    grid.setToroidal(true);

    grid.at(0, 0).setAlive(true);
    grid.at(0, 1).setAlive(true);
    grid.at(0, 2).setAlive(true);

    int neighbors = grid.countAliveNeighbors(2, 1);

    return neighbors == 3;
}

// Test 4 : vérifier qu'un obstacle reste présent après une génération.
bool testObstacle() {
    Grid grid(5, 5);

    grid.at(2, 2).setObstacle(true);

    auto rule = std::make_shared<LifeRule>();
    Game game(grid, rule);

    game.nextGeneration();

    return
        game.getGrid().at(2, 2).isObstacle() &&
        !game.getGrid().at(2, 2).isAlive();
}

// Test 5 : comparer l'exécution séquentielle et parallèle.
bool testParallelGeneration() {
    Grid grid(10, 10);

    grid.at(4, 3).setAlive(true);
    grid.at(4, 4).setAlive(true);
    grid.at(4, 5).setAlive(true);

    auto rule = std::make_shared<LifeRule>();

    Game sequentialGame(grid, rule);
    Game parallelGame(grid, rule);

    sequentialGame.nextGeneration(false);
    parallelGame.nextGeneration(true);

    return sequentialGame.getGrid() == parallelGame.getGrid();
}

// Programme principal des tests.
int main() {
    int passed = 0;
    int total = 5;

    std::cout << "===== TESTS DU JEU DE LA VIE =====\n\n";

    if (testBlinker()) {
        std::cout << "[OK] Test Blinker\n";
        passed++;
    } else {
        std::cout << "[ECHEC] Test Blinker\n";
    }

    if (testStableGrid()) {
        std::cout << "[OK] Test grille stable\n";
        passed++;
    } else {
        std::cout << "[ECHEC] Test grille stable\n";
    }

    if (testToroidalGrid()) {
        std::cout << "[OK] Test grille torique\n";
        passed++;
    } else {
        std::cout << "[ECHEC] Test grille torique\n";
    }

    if (testObstacle()) {
        std::cout << "[OK] Test obstacle\n";
        passed++;
    } else {
        std::cout << "[ECHEC] Test obstacle\n";
    }

    if (testParallelGeneration()) {
        std::cout << "[OK] Test execution parallele\n";
        passed++;
    } else {
        std::cout << "[ECHEC] Test execution parallele\n";
    }

    std::cout << "\n===== RESULTATS =====\n";
    std::cout << passed << "/" << total << " tests reussis.\n";

    return (passed == total) ? 0 : 1;
}