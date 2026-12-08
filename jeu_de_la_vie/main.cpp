#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>

#include "Application.hpp"

int main() {
    try {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));

        Application application("data/grille.txt");
        application.lancer();
    } catch (const std::exception& exception) {
        std::cerr << "ERREUR : " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
