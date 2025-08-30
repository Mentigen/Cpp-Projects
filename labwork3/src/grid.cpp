#include "grid.h"
#include "WriteBMP.h"
#include <cstdint>
#include <iostream>

Coords coords{};

Grid::Grid(Coords coords) {
    min_x = coords.min_x;
    min_y = coords.min_y;
    max_x = coords.max_x;
    max_y = coords.max_y;

    grid = new uint64_t*[max_y - min_y + 1];
    for (int i = 0; i < max_y - min_y + 1; i++) {
        grid[i] = new uint64_t[max_x - min_x + 1]();
    }
}

Grid::~Grid() {
    DeleteGrid();
}

Grid::Grid(const Grid& other) {
    min_x = other.min_x;
    min_y = other.min_y;
    max_x = other.max_x;
    max_y = other.max_y;
    
    grid = new uint64_t*[max_y - min_y + 1];
    for (int i = 0; i < max_y - min_y + 1; i++) {
        grid[i] = new uint64_t[max_x - min_x + 1];
        for (int j = 0; j < max_x - min_x + 1; j++) {
            grid[i][j] = other.grid[i][j];
        }
    }
}

void Grid::DeleteGrid() {
    for (int i = 0; i < max_y - min_y + 1; i++) {
        delete[] grid[i];
    }
    delete[] grid;
    grid = nullptr;
}

void Grid::Set(int x, int y, uint64_t grains) {
    if (grid == nullptr) {
        std::cerr << "Grid is empty" << std::endl;
        return;
    }
    if (x < min_x || x > max_x || y < min_y || y > max_y) {
        std::cerr << "Invalid coordinates" << std::endl;
        return;
    }
    grid[y - min_y][x - min_x] = grains;
}

uint64_t Grid::Get(int x, int y) {
    return grid[y - min_y][x - min_x];
}

void LoadingCoords(Coords* coords, int x, int y, bool ZeroPoint) {
    if (ZeroPoint) {
        coords->min_x = x;
        coords->min_y = y;
        coords->max_x = x + 1;
        coords->max_y = y + 1;
    } else {
        coords->min_x = std::min(coords->min_x, x);
        coords->min_y = std::min(coords->min_y, y);
        coords->max_x = std::max(coords->max_x, x);
        coords->max_y = std::max(coords->max_y, y);
    }
}

void Grid::Expand(bool left, bool up, bool right, bool down){
    uint64_t** new_grid = new uint64_t*[max_y - min_y + 1 + up + down];
    for (int i = 0; i < max_y - min_y + 1 + up + down; ++i) {
        new_grid[i] = new uint64_t[max_x - min_x + 1 + left + right]();
    }

    for (int i = 0; i < max_y - min_y + 1; ++i) {
        for (int j = 0; j < max_x - min_x + 1; ++j) {
            new_grid[i + up][j + left] = grid[i][j];
        }
    }

    for (int i = 0; i < max_y - min_y + 1; ++i) {
        delete[] grid[i];
    }
    delete[] grid;
    grid = new_grid;

    if (left) min_x--;
    if (right) max_x++;
    if (up) min_y--;
    if (down) max_y++;
}

void Grid::PrintGrid() {
    std::cout << std::endl;
    for (int i = 0; i < max_y - min_y + 1; i++) {
        std::cout << "i: " << i << " |   ";
        for (int j = 0; j < max_x - min_x + 1; j++) {
            std::cout << grid[i][j] << "   ";
        }
        std::cout << std::endl;
    }
    std::cout << "     | ";
    for (int j = 0; j < max_x - min_x + 1; j++) {
        std::cout << "j:" << j << ' ';
    }
    std::cout << std::endl;
    std::cout << std::endl;
}
