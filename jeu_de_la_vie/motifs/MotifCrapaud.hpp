#pragma once

#include "MotifForme.hpp"

class MotifCrapaud : public MotifForme {
protected:
    std::vector<DecalageCellule> decalages() const override {
        return {{0, 1}, {0, 2}, {0, 3}, {1, 0}, {1, 1}, {1, 2}};
    }
};
