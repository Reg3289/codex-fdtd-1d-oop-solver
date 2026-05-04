#pragma once

#include "Device.h"

#include <stdexcept>

class BraggGrating : public Device {
private:
    int start_idx;
    int end_idx;
    int period_thickness;
    double n_high;
    double n_low;

public:
    BraggGrating(int start, int end, int thickness, double nh, double nl)
        : start_idx(start), end_idx(end), period_thickness(thickness), n_high(nh), n_low(nl) {
        if (start_idx < 0) {
            throw std::invalid_argument("BraggGrating start index must be non-negative.");
        }
        if (end_idx <= start_idx) {
            throw std::invalid_argument("BraggGrating end index must be greater than start index.");
        }
        if (period_thickness <= 0) {
            throw std::invalid_argument("BraggGrating period thickness must be positive.");
        }
        if (n_high <= 0.0 || n_low <= 0.0) {
            throw std::invalid_argument("BraggGrating refractive indices must be positive.");
        }
    }

    void buildOnGrid(Grid1D& grid) override {
        if (end_idx > grid.size) {
            throw std::out_of_range("BraggGrating range exceeds grid size.");
        }

        double eps_high = n_high * n_high;
        double eps_low = n_low * n_low;
        int period_total = period_thickness * 2;

        for (int mm = start_idx; mm < end_idx; ++mm) {
            if ((mm - start_idx) % period_total < period_thickness) {
                grid.eps_r[mm] = eps_high;
            }
            else {
                grid.eps_r[mm] = eps_low;
            }
        }
    }
};
