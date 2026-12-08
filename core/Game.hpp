#ifndef GAME_HPP
#define GAME_HPP

#include "Grid.hpp"
#include "rules/IRule.hpp"

#include <memory>

class Game {
private:
    Grid grid;

    std::shared_ptr<const IRule> rule;

public:
    Game(
        const Grid& initialGrid,
        std::shared_ptr<const IRule> rule
    );

    const Grid& getGrid() const noexcept;

    Grid& getGrid() noexcept;

    bool nextGeneration(bool parallel = false);
};

#endif