#pragma once

#include "ShapePattern.hpp"

class GliderPattern : public ShapePattern {
protected:
    std::vector<CellOffset> offsets() const override {
        return {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}};
    }
};
