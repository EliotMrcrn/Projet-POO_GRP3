#pragma once

#include "ShapePattern.hpp"

class BlinkerPattern : public ShapePattern {
protected:
    std::vector<CellOffset> offsets() const override {
        return {{0, -1}, {0, 0}, {0, 1}};
    }
};
