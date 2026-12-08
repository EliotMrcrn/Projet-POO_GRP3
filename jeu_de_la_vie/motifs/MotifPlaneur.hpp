#pragma once

#include "MotifForme.hpp"

class MotifPlaneur : public MotifForme {
protected:
    std::vector<DecalageCellule> decalages() const override {
        return {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}};
    }
};
