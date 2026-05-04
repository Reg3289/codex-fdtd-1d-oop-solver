#pragma once

#include "Grid1D.h"

#include <cmath>
#include <stdexcept>

class PML {
private:
    int thickness;
    double m_order;
    double R_err;

public:
    PML(int thick) : thickness(thick), m_order(3.0), R_err(1e-6) {
        if (thickness <= 0) {
            throw std::invalid_argument("PML thickness must be positive.");
        }
    }

    void applyToGrid(Grid1D& grid) {
        if (thickness * 2 >= grid.size) {
            throw std::out_of_range("PML thickness is too large for the grid.");
        }

        for (int mm = 0; mm < grid.size; ++mm) {
            grid.ce_a[mm] = 1.0;
            grid.ce_b[mm] = grid.IMP0 / grid.eps_r[mm];
        }
        for (int mm = 0; mm < grid.size - 1; ++mm) {
            grid.ch_a[mm] = 1.0;
            grid.ch_b[mm] = 1.0 / grid.IMP0;
        }

        double gamma_max = -(m_order + 1.0) * std::log(R_err) / (4.0 * thickness);

        for (int mm = 0; mm < thickness; ++mm) {
            double depth = thickness - mm;
            double gamma = gamma_max * std::pow(depth / thickness, m_order);
            grid.ce_a[mm] = (1.0 - gamma) / (1.0 + gamma);
            grid.ce_b[mm] = (grid.IMP0 / grid.eps_r[mm]) / (1.0 + gamma);

            if (mm < thickness - 1) {
                double depth_h = thickness - mm - 0.5;
                double gamma_h = gamma_max * std::pow(depth_h / thickness, m_order);
                grid.ch_a[mm] = (1.0 - gamma_h) / (1.0 + gamma_h);
                grid.ch_b[mm] = (1.0 / grid.IMP0) / (1.0 + gamma_h);
            }
        }

        for (int mm = grid.size - thickness; mm < grid.size; ++mm) {
            double depth = mm - (grid.size - thickness) + 1.0;
            double gamma = gamma_max * std::pow(depth / thickness, m_order);
            grid.ce_a[mm] = (1.0 - gamma) / (1.0 + gamma);
            grid.ce_b[mm] = (grid.IMP0 / grid.eps_r[mm]) / (1.0 + gamma);
        }
        for (int mm = grid.size - thickness; mm < grid.size - 1; ++mm) {
            double depth_h = mm - (grid.size - thickness) + 1.5;
            double gamma_h = gamma_max * std::pow(depth_h / thickness, m_order);
            grid.ch_a[mm] = (1.0 - gamma_h) / (1.0 + gamma_h);
            grid.ch_b[mm] = (1.0 / grid.IMP0) / (1.0 + gamma_h);
        }
    }
};
