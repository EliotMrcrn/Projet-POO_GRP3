#ifndef LIFE_RULE_HPP
#define LIFE_RULE_HPP

#include "IRule.hpp"

class LifeRule final : public IRule {
public:
    bool computeNextState(
        const CellState& currentState,
        int aliveNeighbors
    ) const override;
};

#endif