#include "strategy.h"
#include <climits>

OrderedStrategy::OrderedStrategy(uint64_t w, uint64_t h) {
    width = w;
    height = h;
}

std::pair<uint64_t, uint64_t> OrderedStrategy::getNextShot() {
    auto result = std::make_pair(currentX, currentY);
    currentX++;
    if (currentX >= width) {
        currentX = 0;
        currentY++;
    }
    return result;
}

void OrderedStrategy::setResult(const std::string& result) {
}

void OrderedStrategy::reset() {
    currentX = 0;
    currentY = 0;
}

void OrderedStrategy::updateShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells) {
}

void OrderedStrategy::syncWithShotsMap(const std::vector<std::vector<bool>>& shotsMap) {
}

CustomStrategy::CustomStrategy(uint64_t w, uint64_t h) {
    width = w;
    height = h;
    probability.resize(height, std::vector<int>(width, 0));
    shotsMap.resize(height, std::vector<bool>(width, false));
    initProbability();
}

void CustomStrategy::initProbability() {
    for (uint64_t size = 1; size <= 4; size++) {
        for (uint64_t y = 0; y < height; y++) {
            for (uint64_t x = 0; x < width; x++) {
                if (canPlaceShip(x, y, size, true)) {
                    for (uint64_t i = 0; i < size; i++) {
                        probability[y][x + i]++;
                    }
                }
                if (canPlaceShip(x, y, size, false)) {
                    for (uint64_t i = 0; i < size; i++) {
                        probability[y + i][x]++;
                    }
                }
            }
        }
    }
}

bool CustomStrategy::canPlaceShip(uint64_t x, uint64_t y, uint64_t size, bool horizontal) {
    if (horizontal) {
        if (x + size > width) return false;
        return true;
    } else {
        if (y + size > height) return false;
        return true;
    }
}

std::pair<uint64_t, uint64_t> CustomStrategy::findMaxProbability() {
    uint64_t maxX = 0, maxY = 0;
    int maxProb = -1;
    
    for (uint64_t y = 0; y < height; y++) {
        for (uint64_t x = 0; x < width; x++) {
            if (probability[y][x] > maxProb) {
                maxProb = probability[y][x];
                maxX = x;
                maxY = y;
            }
        }
    }
    
    return std::make_pair(maxX, maxY);
}

std::pair<uint64_t, uint64_t> CustomStrategy::getNextShot() {
    if (!hits.empty()) {
        auto nextShot = tryGetFinishingShot();
        if (nextShot.first < width) {  
            return nextShot;
        }
    }
    
    for (int attempt = 0; attempt < 100; attempt++) { 
        auto shot = findMaxProbability();
        if (probability[shot.second][shot.first] != INT_MIN) {
            probability[shot.second][shot.first] = INT_MIN;
            return shot;
        }
    }
    
    for (uint64_t y = 0; y < height; y++) {
        for (uint64_t x = 0; x < width; x++) {
            if (probability[y][x] != INT_MIN) {
                probability[y][x] = INT_MIN;
                return std::make_pair(x, y);
            }
        }
    }
    
    return std::make_pair(0, 0);
}

std::pair<uint64_t, uint64_t> CustomStrategy::tryGetFinishingShot() {
    if (hits.empty()) {
        return std::make_pair(width, height);
    }

    if (hits.size() == 1) {
        auto& hit = hits[0];
        if (possibleDirections.empty()) {
            if (hit.second > 0) possibleDirections.push_back(UP);
            if (hit.first < width - 1) possibleDirections.push_back(RIGHT);
            if (hit.second < height - 1) possibleDirections.push_back(DOWN);
            if (hit.first > 0) possibleDirections.push_back(LEFT);
        }
        
        while (!possibleDirections.empty()) {
            Direction dir = possibleDirections.back();
            possibleDirections.pop_back();
            
            uint64_t newX = hit.first;
            uint64_t newY = hit.second;
            
            switch (dir) {
                case UP: newY--; break;
                case RIGHT: newX++; break;
                case DOWN: newY++; break;
                case LEFT: newX--; break;
            }
            
            if (newX < width && newY < height && probability[newY][newX] != INT_MIN) {
                return std::make_pair(newX, newY);
            }
        }
    } else {
        bool isVertical = hits[0].first == hits[1].first;
        
        if (isVertical) {
            uint64_t minY = height, maxY = 0;
            for (const auto& hit : hits) {
                minY = std::min(minY, hit.second);
                maxY = std::max(maxY, hit.second);
            }
            
            if (minY > 0 && probability[minY-1][hits[0].first] != INT_MIN) {
                return std::make_pair(hits[0].first, minY-1);
            }
            if (maxY < height-1 && probability[maxY+1][hits[0].first] != INT_MIN) {
                return std::make_pair(hits[0].first, maxY+1);
            }
        } else {
            uint64_t minX = width, maxX = 0;
            for (const auto& hit : hits) {
                minX = std::min(minX, hit.first);
                maxX = std::max(maxX, hit.first);
            }
            
            if (minX > 0 && probability[hits[0].second][minX-1] != INT_MIN) {
                return std::make_pair(minX-1, hits[0].second);
            }
            if (maxX < width-1 && probability[hits[0].second][maxX+1] != INT_MIN) {
                return std::make_pair(maxX+1, hits[0].second);
            }
        }
    }

    return std::make_pair(width, height);
}

void CustomStrategy::recalculateAroundHit(const std::pair<uint64_t, uint64_t>& hit) {
    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};
    
    for (int i = 0; i < 4; i++) {
        uint64_t newX = hit.first + dx[i];
        uint64_t newY = hit.second + dy[i];
        
        if (newX < width && newY < height && probability[newY][newX] != INT_MIN) {
            probability[newY][newX] *= 2;  
        }
    }
}

void CustomStrategy::setResult(const std::string& result) {
    if (result == "miss") {
        probability[lastShot.second][lastShot.first] = INT_MIN;
        shotsMap[lastShot.second][lastShot.first] = true;
    }
    else if (result == "hit") {
        probability[lastShot.second][lastShot.first] = INT_MIN;
        shotsMap[lastShot.second][lastShot.first] = true;
        hits.push_back(lastShot);
        recalculateAroundHit(lastShot);
    }
    else if (result == "kill") {
        probability[lastShot.second][lastShot.first] = INT_MIN;
        shotsMap[lastShot.second][lastShot.first] = true;
        hits.push_back(lastShot);
        
        uint64_t minX = width, maxX = 0;
        uint64_t minY = height, maxY = 0;
        
        for (const auto& hit : hits) {
            minX = std::min(minX, hit.first);
            maxX = std::max(maxX, hit.first);
            minY = std::min(minY, hit.second);
            maxY = std::max(maxY, hit.second);
            shotsMap[hit.second][hit.first] = true;
        }
        
        uint64_t startX = minX > 0 ? minX - 1 : 0;
        uint64_t endX = std::min(maxX + 1, width - 1);
        uint64_t startY = minY > 0 ? minY - 1 : 0;
        uint64_t endY = std::min(maxY + 1, height - 1);
        
        for (uint64_t y = startY; y <= endY; y++) {
            for (uint64_t x = startX; x <= endX; x++) {
                shotsMap[y][x] = true;
                probability[y][x] = INT_MIN;  
            }
        }
        
        hits.clear();
        possibleDirections.clear();  
    }
}

void CustomStrategy::clearShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells) {
    uint64_t minX = width, maxX = 0;
    uint64_t minY = height, maxY = 0;
    
    for (const auto& cell : shipCells) {
        minX = std::min(minX, cell.first);
        maxX = std::max(maxX, cell.first);
        minY = std::min(minY, cell.second);
        maxY = std::max(maxY, cell.second);
    }
    
    uint64_t startX = minX > 0 ? minX - 1 : 0;
    uint64_t endX = std::min(maxX + 1, width - 1);
    uint64_t startY = minY > 0 ? minY - 1 : 0;
    uint64_t endY = std::min(maxY + 1, height - 1);
    
    for (uint64_t y = startY; y <= endY; y++) {
        for (uint64_t x = startX; x <= endX; x++) {
            probability[y][x] = INT_MIN;
        }
    }
}

void CustomStrategy::recalculateProbability() {
    std::vector<std::vector<bool>> marked(height, std::vector<bool>(width, false));
    for (uint64_t y = 0; y < height; y++) {
        for (uint64_t x = 0; x < width; x++) {
            if (probability[y][x] == INT_MIN) {
                marked[y][x] = true;
            }
        }
    }
    
    for (auto& row : probability) {
        std::fill(row.begin(), row.end(), 0);
    }
    
    for (uint64_t y = 0; y < height; y++) {
        for (uint64_t x = 0; x < width; x++) {
            if (marked[y][x]) {
                probability[y][x] = INT_MIN;
            }
        }
    }
    
    initProbability();
}

void CustomStrategy::reset() {
    for (auto& row : probability) {
        std::fill(row.begin(), row.end(), 0);
    }
    for (auto& row : shotsMap) {  
        std::fill(row.begin(), row.end(), false);
    }
    hits.clear();
    possibleDirections.clear();
    initProbability();
}

void CustomStrategy::updateShipArea(const std::vector<std::pair<uint64_t, uint64_t>>& shipCells) {
    clearShipArea(shipCells); 
}

void CustomStrategy::syncWithShotsMap(const std::vector<std::vector<bool>>& shotsMap) {
    for (uint64_t y = 0; y < height; y++) {
        for (uint64_t x = 0; x < width; x++) {
            if (shotsMap[y][x]) {
                probability[y][x] = INT_MIN;
            }
        }
    }
}

void Strategy::saveLastShot(uint64_t x, uint64_t y) {
    lastShot = std::make_pair(x, y);
}