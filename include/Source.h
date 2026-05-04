#pragma once

#include "Grid1D.h"

#include <cmath>
#include <stdexcept>

class Source {
public:
    int position;

    Source(int pos) : position(pos) {
        if (position < 0) {
            throw std::invalid_argument("Source position must be non-negative.");
        }
    }

    virtual ~Source() {}
    virtual void injectH(Grid1D& grid, int qTime) = 0;
    virtual void injectE(Grid1D& grid, int qTime) = 0;
};

class UnidirectionalSource : public Source {
public:
    UnidirectionalSource(int pos) : Source(pos) {}

    double getPulse(int qTime) {
        double arg = (qTime + 1.0) - 40.0;
        return std::exp(-std::pow(arg, 2) / 25.0);
    }

    void injectH(Grid1D& grid, int qTime) override {
        if (position < 0 || position >= grid.size - 1) {
            throw std::out_of_range("UnidirectionalSource H injection position is outside the grid.");
        }
        grid.hy[position] -= getPulse(qTime) / grid.IMP0;
    }

    void injectE(Grid1D& grid, int qTime) override {
        if (position < 0 || position >= grid.size) {
            throw std::out_of_range("UnidirectionalSource E injection position is outside the grid.");
        }
        grid.ez[position] += getPulse(qTime);
    }
};

class TFSFSource : public Source {
public:
    double delay;
    double width;

    TFSFSource(int pos) : Source(pos), delay(40.0), width(5.0) {}

    double getE_inc(double time_step) {
        double arg = time_step - delay;
        return std::exp(-std::pow(arg, 2) / (width * width));
    }

    void injectH(Grid1D& grid, int qTime) override {
        if (position <= 0 || position >= grid.size) {
            throw std::out_of_range("TFSFSource H injection requires 0 < position < grid.size.");
        }
        grid.hy[position - 1] -= getE_inc(qTime) * grid.ch_b[position - 1];
    }

    void injectE(Grid1D& grid, int qTime) override {
        if (position <= 0 || position >= grid.size) {
            throw std::out_of_range("TFSFSource E injection requires 0 < position < grid.size.");
        }
        double H_inc = getE_inc(qTime + 1.0) / grid.IMP0;
        grid.ez[position] += H_inc * grid.ce_b[position];
    }
};
