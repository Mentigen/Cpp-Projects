#pragma once
#include <array>
#include <cstdint>
#include <utility>
#include <vector>

struct Ship {
    uint64_t size;
    bool isVertical;
    uint64_t x;
    uint64_t y;
    Ship(uint64_t s, bool v, uint64_t px, uint64_t py) 
        : size(s), isVertical(v), x(px), y(py) {}
};

class Player {
public:
    virtual ~Player() = default;
    bool isAlive();
    uint64_t cells = 0;
    uint64_t warship_count[4] = {0, 0, 0, 0};
    std::vector<Ship> ships;

    void addShip(uint64_t size, bool isVertical, uint64_t x, uint64_t y);
};