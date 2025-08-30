#pragma once
#include <cstdint>
#include "grid.h"
#include "writeBMP.h"

class Sandpile{
public:
    void iterate(Grid& grid);
    void simulate(Grid& grid, int max_iter, int freq, const char* output_dir, BMP& BMP);
    bool isStable(Grid& grid);
    void PrintSandpile();
};