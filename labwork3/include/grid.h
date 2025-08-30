#pragma once
#include <cstdint>

struct Coords { int min_x, min_y, max_x, max_y; };

void LoadingCoords(Coords* coords, int x, int y, bool ZeroPoint);

class Grid{
public:
    Grid(Coords coords);
    ~Grid();
    Grid(const Grid &other);

    uint64_t **grid;
    int min_x, max_x;
    int min_y, max_y;
    int IterCount = 0;

    uint64_t Get(int x, int y);
    void Set(int x, int y, uint64_t grains);
    void Expand(bool left, bool up, bool right, bool down);
    void PrintGrid();
    void DeleteGrid();
};