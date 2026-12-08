#ifndef IRULE_HPP
#define IRULE_HPP

#include "core/CellState.hpp"

class IRule {
public:
    virtual ~IRule() = default;

    virtual bool computeNextState(
        const CellState& currentState,
        int aliveNeighbors
    ) const = 0;
};

#endif