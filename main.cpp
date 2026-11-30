#include "core/Game.hpp"
#include "rules/LifeRule.hpp"

#include <iostream>
#include <fstream>
#include <memory>
#include <filesystem>
#include <string>
#include <stdexcept>

namespace fs = std::filesystem;

// Lire la grille depuis un fichier.
Grid loadGrid(const std::string& filename) {

    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + filename
        );
    }

    std::size_t rows;
    std::size_t cols;

    if (!(file >> rows >> cols)) {
        throw std::runtime_error(
            "Dimensions invalides dans le fichier."
        );
    }

    if (rows == 0 || cols == 0) {
        throw std::runtime_error(
            "Les dimensions doivent etre positives."
        );
    }

    Grid grid(rows, cols);

    for (std::size_t i = 0; i < rows; ++i) {

        for (std::size_t j = 0; j < cols; ++j) {

            int value;

            if (!(file >> value) || (value != 0 && value != 1)) {
                throw std::runtime_error(
                    "Contenu invalide dans le fichier de grille."
                );
            }

            grid.at(i, j).setAlive(value == 1);
        }
    }

    return grid;
}

// Afficher la grille dans la console.
void displayGrid(const Grid& grid) {

    for (std::size_t i = 0; i < grid.getRows(); ++i) {

        for (std::size_t j = 0; j < grid.getCols(); ++j) {

            std::cout
                << (grid.at(i, j).isAlive() ? "1 " : "0 ");
        }

        std::cout << '\n';
    }
}

// Enregistrer une génération dans un fichier.
void saveGeneration(
    const Grid& grid,
    const fs::path& outputDirectory,
    int generation
) {

    fs::path filename =
        outputDirectory / ("generation_" +
        std::to_string(generation) + ".txt");

    std::ofstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Impossible de creer le fichier de sortie."
        );
    }

    file << grid.getRows() << " " << grid.getCols() << '\n';

    for (std::size_t i = 0; i < grid.getRows(); ++i) {

        for (std::size_t j = 0; j < grid.getCols(); ++j) {

            file << (grid.at(i, j).isAlive() ? 1 : 0) << " ";
        }

        file << '\n';
    }
}

int main(int argc, char* argv[]) {

    try {

        // Fichier d'entrée par défaut.
        std::string inputFile = "data/grille.txt";

        // Nombre maximal de générations.
        int maxGenerations = 100;

        // Possibilité de choisir le fichier et le nombre
        // de générations depuis la ligne de commande.
        if (argc >= 2) {
            inputFile = argv[1];
        }

        if (argc >= 3) {

            maxGenerations = std::stoi(argv[2]);

            if (maxGenerations < 0) {
                throw std::invalid_argument(
                    "Le nombre de generations doit etre positif."
                );
            }
        }

        // Charger la grille.
        Grid initialGrid = loadGrid(inputFile);

        // Créer la règle du jeu.
        auto rule = std::make_shared<LifeRule>();

        // Créer le jeu.
        Game game(initialGrid, rule);

        // Créer le dossier de sortie.
        fs::path outputDirectory =
            fs::path(inputFile + "_out");

        fs::create_directories(outputDirectory);

        std::cout << "===== JEU DE LA VIE =====\n";

        std::cout << "\nGeneration 0\n";

        displayGrid(game.getGrid());

        saveGeneration(
            game.getGrid(),
            outputDirectory,
            0
        );

        // Simulation.
        for (int generation = 1;
             generation <= maxGenerations;
             ++generation) {

            bool changed = game.nextGeneration();

            std::cout << "\nGeneration "
                      << generation << "\n";

            displayGrid(game.getGrid());

            saveGeneration(
                game.getGrid(),
                outputDirectory,
                generation
            );

            if (!changed) {

                std::cout << "\nLa grille est stable.\n";

                break;
            }
        }

        std::cout << "\nSimulation terminee.\n";

        std::cout << "Resultats enregistres dans : "
                  << outputDirectory.string()
                  << '\n';

    }
    catch (const std::exception& exception) {

        std::cerr << "\nERREUR : "
                  << exception.what()
                  << '\n';

        return 1;
    }

    return 0;
}