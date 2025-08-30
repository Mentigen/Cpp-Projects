#include "sandpile.h"
#include "writeBMP.h"
#include <cstdint>
#include <iostream>

bool Sandpile::isStable(Grid& grid) {
    for (int i = 0; i < grid.max_y - grid.min_y + 1; i++) {
        for (int j = 0; j < grid.max_x - grid.min_x + 1; j++) {
            if (grid.Get(i, j) > 3) return false;
        }
    }
    return true;
}

void Sandpile::iterate(Grid& grid) {
  for (int i = 0; i < grid.max_y - grid.min_y + 1; i++) {
    for (int j = 0; j < grid.max_x - grid.min_x + 1; j++) {
      grid.PrintGrid();
      if (grid.Get(i, j) >= 4) {
        uint64_t grains = grid.Get(i, j) / 4;
        grid.Set(i, j, grid.Get(i, j) % 4);
        if (j - 1 < grid.min_x) { grid.Expand(1, 0, 0, 0); /*std::cout << "left" << std::endl;*/};
        if (j + 1 > grid.max_x) { grid.Expand(0, 0, 1, 0); /*std::cout << "right" << std::endl;*/ };
        if (i + 1 > grid.max_y) { grid.Expand(0, 0, 0, 1); /*std::cout << "down" << std::endl;*/ };
        if (i - 1 < grid.min_y) { grid.Expand(0, 1, 0, 0); /*std::cout << "up" << std::endl;*/ };
        grid.Set(i, j + 1, grid.Get(i, j + 1) + grains); // Право
        grid.Set(i, j - 1, grid.Get(i, j - 1) + grains); // Лево
        grid.Set(i + 1, j, grid.Get(i + 1, j) + grains); // Вниз
        grid.Set(i - 1, j, grid.Get(i - 1, j) + grains); // Вверх
      }
    }
  }
}

void Sandpile::simulate(Grid& grid, int max_iter, int freq, const char* output_dir, BMP& BMP) {
  for (int iter = 1; iter <= max_iter; iter++) {
    iterate(grid);
    if  (iter % freq == 0) {
      BMP.WriteBMP(grid, output_dir, iter);
    }
    if (isStable(grid)) break;
  }  
}