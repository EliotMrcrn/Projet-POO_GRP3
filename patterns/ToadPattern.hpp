#pragma once

#include "ShapePattern.hpp"

class ToadPattern : public ShapePattern {
protected:
    std::vector<CellOffset> offsets() const override {
        return {{0, 1}, {0, 2}, {0, 3}, {1, 0}, {1, 1}, {1, 2}};
    }
};
