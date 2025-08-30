#include "player.h"

bool Player::isAlive() { return cells > 0; }

void Player::addShip(uint64_t size, bool isVertical, uint64_t x, uint64_t y) {
    ships.emplace_back(size, isVertical, x, y);
    cells += size;
}