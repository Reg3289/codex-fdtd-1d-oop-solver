#pragma once

#include "BraggGrating.h"
#include "Device.h"

#include <stdexcept>

class FabryPerotCavity : public Device {
private:
    BraggGrating left_mirror;
    BraggGrating right_mirror;

public:
    FabryPerotCavity(int start_idx, int mirror_length, int cavity_length, int period_thickness, double n_high, double n_low)
        : left_mirror(start_idx, start_idx + mirror_length, period_thickness, n_high, n_low),
          right_mirror(start_idx + mirror_length + cavity_length, start_idx + 2 * mirror_length + cavity_length, period_thickness, n_high, n_low) {
        if (mirror_length <= 0) {
            throw std::invalid_argument("FabryPerotCavity mirror length must be positive.");
        }
        if (cavity_length < 0) {
            throw std::invalid_argument("FabryPerotCavity cavity length must be non-negative.");
        }
    }

    void buildOnGrid(Grid1D& grid) override {
        left_mirror.buildOnGrid(grid);
        right_mirror.buildOnGrid(grid);
    }
};
