#pragma once
#include <vector>
#include <cstdint>
#include <utility>
#include <string>

enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

class Strategy {
protected:
    uint64_t width;
    uint64_t height;
    std::pair<uint64_t, uint64_t> lastShot;
    std::vector<std::vector<bool>> shotsMap;
    std::vector<std::pair<uint64_t, uint64_t>> hits;

public:
    virtual std::pair<uint64_t, uint64_t> getNextShot() = 0;
    virtual void setResult(const std::string& result) = 0;
    virtual void reset() = 0;
    virtual void updateShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells) = 0;
    virtual void syncWithShotsMap(const std::vector<std::vector<bool>>& map) {
        shotsMap = map;
    }
    void saveLastShot(uint64_t x, uint64_t y);
    virtual ~Strategy() = default;
    virtual const std::vector<std::pair<uint64_t, uint64_t>>& getHits() const { return hits; }
    
    virtual void copyStateFrom(const Strategy* other) {
        if (other) {
            hits = other->hits;
            shotsMap = other->shotsMap;
            lastShot = other->lastShot;
        }
    }
};

class OrderedStrategy : public Strategy {
public:
    OrderedStrategy(uint64_t w, uint64_t h);
    std::pair<uint64_t, uint64_t> getNextShot() override;
    void setResult(const std::string& result) override;
    void reset() override;
    void updateShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells) override;
    void syncWithShotsMap(const std::vector<std::vector<bool>>& shotsMap) override;

    uint64_t currentX = 0;
    uint64_t currentY = 0;
};


class CustomStrategy : public Strategy {
public:
    CustomStrategy(uint64_t w, uint64_t h);
    std::pair<uint64_t, uint64_t> getNextShot() override;
    void setResult(const std::string& result) override;
    void reset() override;
    void updateShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells) override;
    void syncWithShotsMap(const std::vector<std::vector<bool>>& shotsMap) override;

    uint64_t currentX = 0;
    uint64_t currentY = 0;
    bool isHunting = false;

private:
    std::vector<std::vector<int>> probability;
    std::vector<Direction> possibleDirections;
    
    void initProbability();
    bool canPlaceShip(uint64_t x, uint64_t y, uint64_t size, bool horizontal);
    std::pair<uint64_t, uint64_t> findMaxProbability();
    std::pair<uint64_t, uint64_t> tryGetFinishingShot();
    void recalculateAroundHit(const std::pair<uint64_t, uint64_t>& hit);
    void clearShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells);
    void recalculateProbability();
};