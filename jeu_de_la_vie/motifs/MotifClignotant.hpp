#pragma once

#include "MotifForme.hpp"

class MotifClignotant : public MotifForme {
protected:
    std::vector<DecalageCellule> decalages() const override {
        return {{0, -1}, {0, 0}, {0, 1}};
    }
};
