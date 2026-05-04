#pragma once

#include "Grid1D.h"

class Device {
public:
    virtual ~Device() {}
    virtual void buildOnGrid(Grid1D& grid) = 0;
};
