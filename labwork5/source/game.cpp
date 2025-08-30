#include "game.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <random> 

Game::Game() : width(0), height(0), gameStarted(false), remainingCells(0), isMyTurn(false), enemyLost(false) {
    std::fill(warship_count, warship_count + 4, 0);
    hitMap = std::vector<std::vector<int>>(100, std::vector<int>(100, 0)); 
    shotsMap = std::vector<std::vector<bool>>(100, std::vector<bool>(100, false));
}

Game::~Game() = default;

void Game::setStrategy(const std::string& cmd) {
    if (width == 0 || height == 0) {
        std::cout << "failed" << std::endl;
        return;
    }

    std::unique_ptr<Strategy> newStrategy;
    if (cmd == "ordered") {
        newStrategy = std::make_unique<OrderedStrategy>(width, height);
    }
    else if (cmd == "custom") {
        newStrategy = std::make_unique<CustomStrategy>(width, height);
    }
    
    if (newStrategy && currentStrategy) {
        newStrategy->copyStateFrom(currentStrategy.get());
    }
    
    currentStrategy = std::move(newStrategy);
    std::cout << "ok" << std::endl;
}

void Game::createGame(const std::string& cmd) {
    if (cmd != "master" && cmd != "slave") {
        std::cout << "failed" << std::endl;
        return;
    }
    
    role = cmd;
    isMyTurn = (role == "slave"); 
    gameStarted = false;
    remainingCells = 0;
    ships.clear();
    enemyLost = false;
    enemyShipsRemaining = 0; 
    shotsMap = std::vector<std::vector<bool>>(100, std::vector<bool>(100, false));

    if (role == "master") {
        width = 10;
        height = 10;
        std::fill(warship_count, warship_count + 4, 0);
        warship_count[0] = 4;  
        warship_count[1] = 3;  
        warship_count[2] = 2;  
        warship_count[3] = 1;  
    }
    
    if (width > 0 && height > 0) {
        currentStrategy = std::make_unique<CustomStrategy>(width, height);
    }
    
    std::cout << "ok" << std::endl;
}

bool Game::finished() {
    if (!gameStarted) return false;
    return remainingCells == 0 || enemyLost;
}

bool Game::lose() {
    if (!gameStarted) return false;
    return remainingCells == 0;  
}

bool Game::win() {
    if (!gameStarted) return false;
    return enemyLost;  
}

void Game::setFieldHeight(const std::string& cmd) {
    uint64_t newHeight = std::stoull(cmd);
    if (newHeight == 0) {
        std::cout << "failed" << std::endl;
        return;
    }
    height = newHeight;
    std::cout << "ok" << std::endl;
}

void Game::setFieldWidth(const std::string& cmd) {
    uint64_t newWidth = std::stoull(cmd);
    if (newWidth == 0) {
        std::cout << "failed" << std::endl;
        return;
    }
    width = newWidth;
    std::cout << "ok" << std::endl;
}

void Game::setWarshipCount(uint64_t type, uint64_t count) {
    if (type >= 4) {
        std::cout << "failed" << std::endl;
        return;
    }
    warship_count[type] = count;
    std::cout << "ok" << std::endl;
}

void Game::getFieldHeight() {
    std::cout << height << std::endl;
}

void Game::getFieldWidth() {
    std::cout << width << std::endl;
}

void Game::getWarshipCount(uint64_t type) {
    if (type >= 4) {
        std::cout << "0" << std::endl;
        return;
    }
    std::cout << warship_count[type] << std::endl;
}

void Game::setResult(const std::string& result) {
    if (currentStrategy) {
        if (result == "kill") {
            currentStrategy->saveLastShot(lastShot.first, lastShot.second);
            currentStrategy->setResult("hit"); 
            
            auto hits = currentStrategy->getHits();
            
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
                }
            }
            
            currentStrategy->setResult("kill");
            enemyShipsRemaining--;
            isMyTurn = true;
            
            if (enemyShipsRemaining == 0) {
                enemyLost = true;
            }
        } else if (result == "hit") {
            shotsMap[lastShot.second][lastShot.first] = true;
            currentStrategy->setResult(result);
            isMyTurn = true;
        } else if (result == "miss") {
            shotsMap[lastShot.second][lastShot.first] = true;
            currentStrategy->setResult(result);
            isMyTurn = false;
        }
    }
    std::cout << "ok" << std::endl;
}

void Game::startGame() {
    if (width == 0 || height == 0) {
        std::cout << "failed" << std::endl;
        return;
    }
    
    bool hasShips = false;
    for (int i = 0; i < 4; i++) {
        if (warship_count[i] > 0) {
            hasShips = true;
            break;
        }
    }
    
    if (!hasShips) {
        std::cout << "failed" << std::endl;
        return;
    }

    if (!placeShipsAutomatically()) {
        std::cout << "failed" << std::endl;
        return;
    }

    remainingCells = 0;
    for (const auto& ship : ships) {
        remainingCells += ship.size;
    }

    enemyShipsRemaining = 0;
    for (int i = 0; i < 4; i++) {
        enemyShipsRemaining += warship_count[i];
    }
    
    shotsMap = std::vector<std::vector<bool>>(height, std::vector<bool>(width, false));
    if (currentStrategy) {
        currentStrategy->reset(); 
    }
    
    gameStarted = true;
    std::cout << "ok" << std::endl;
}

void Game::stopGame() {
    gameStarted = false;
    std::cout << "ok" << std::endl;
}

void Game::dump(const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cout << "failed" << std::endl;
        return;
    }

    file << width << " " << height << std::endl;
    
    for (const auto& ship : ships) {
        file << ship.size << " "
             << (ship.isVertical ? "v" : "h") << " "
             << ship.x << " " 
             << ship.y << std::endl;
    }
    
    file.close();
    std::cout << "ok" << std::endl;
}

void Game::load(const std::string& path) {
    if (gameStarted) {
        std::cout << "failed" << std::endl;
        return;
    }

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "failed" << std::endl;
        return;
    }

    width = height = 0;
    std::fill(warship_count, warship_count + 4, 0);
    ships.clear();
    remainingCells = 0;

    if (!(file >> width >> height) || width == 0 || height == 0) {
        std::cout << "failed" << std::endl;
        return;
    }

    uint64_t size, x, y;
    std::string orientation;

    while (file >> size >> orientation >> x >> y) {
        if (size < 1 || size > 4 || 
            (orientation != "v" && orientation != "h") ||
            x >= width || y >= height) {
            std::cout << "failed" << std::endl;
            return;
        }

        bool isVertical = (orientation == "v");
        if ((isVertical && y + size > height) ||
            (!isVertical && x + size > width)) {
            std::cout << "failed" << std::endl;
            return;
        }

        Ship newShip(size, isVertical, x, y);

        if (isOverlapping(newShip, ships) || hasAdjacentShips(newShip, ships)) {
            std::cout << "failed" << std::endl;
            return;
        }

        warship_count[size-1]++;
        ships.push_back(newShip);
        remainingCells += size;
    }

    std::cout << "ok" << std::endl;
}

bool Game::isOverlapping(const Ship& newShip, const std::vector<Ship>& ships) {
    for (const auto& existingShip : ships) {
        uint64_t newMinX = newShip.x;
        uint64_t newMaxX = newShip.x + (newShip.isVertical ? 0 : newShip.size - 1);
        uint64_t newMinY = newShip.y;
        uint64_t newMaxY = newShip.y + (newShip.isVertical ? newShip.size - 1 : 0);

        uint64_t existingMinX = existingShip.x;
        uint64_t existingMaxX = existingShip.x + (existingShip.isVertical ? 0 : existingShip.size - 1);
        uint64_t existingMinY = existingShip.y;
        uint64_t existingMaxY = existingShip.y + (existingShip.isVertical ? existingShip.size - 1 : 0);

        if (newMaxX >= existingMinX && newMinX <= existingMaxX &&
            newMaxY >= existingMinY && newMinY <= existingMaxY) {
            return true;
        }
    }
    return false;
}

bool Game::hasAdjacentShips(const Ship& newShip, const std::vector<Ship>& ships) {
    for (const auto& existingShip : ships) {
        uint64_t newMinX = newShip.x > 0 ? newShip.x - 1 : newShip.x;
        uint64_t newMaxX = newShip.x + (newShip.isVertical ? 0 : newShip.size - 1) + 1;
        uint64_t newMinY = newShip.y > 0 ? newShip.y - 1 : newShip.y;
        uint64_t newMaxY = newShip.y + (newShip.isVertical ? newShip.size - 1 : 0) + 1;

        uint64_t existingMinX = existingShip.x;
        uint64_t existingMaxX = existingShip.x + (existingShip.isVertical ? 0 : existingShip.size - 1);
        uint64_t existingMinY = existingShip.y;
        uint64_t existingMaxY = existingShip.y + (existingShip.isVertical ? existingShip.size - 1 : 0);

        if (newMaxX >= existingMinX && newMinX <= existingMaxX &&
            newMaxY >= existingMinY && newMinY <= existingMaxY) {
            return true;
        }
    }
    return false;
}

void Game::shot() {
    if (!gameStarted) {
        std::cout << "failed: game not started" << std::endl;
        return;
    }

    if (!isMyTurn) {
        std::cout << "failed: it's your turn" << std::endl;
        return;
    }
    
    if (!currentStrategy) {
        currentStrategy = std::make_unique<CustomStrategy>(width, height);
    }
    
    currentStrategy->syncWithShotsMap(shotsMap);
    
    auto shot = currentStrategy->getNextShot();
    
    if (shot.first >= width || shot.second >= height) {
        std::cout << "failed: invalid coordinates (" << shot.first << "," << shot.second << ")" << std::endl;
        return;
    }
    
    // std::cout << "Debug: shotsMap[" << shot.second << "][" << shot.first << "] = " 
            //   << (shotsMap[shot.second][shot.first] ? "true" : "false") << std::endl;
    
    if (shotsMap[shot.second][shot.first]) {
        // std::cout << "failed: already shot at (" << shot.first << "," << shot.second << ")" << std::endl;
        return;
    }
    
    lastShot = shot;
    
    shotsMap[shot.second][shot.first] = true;
    currentStrategy->saveLastShot(shot.first, shot.second);
    
    std::cout << shot.first << " " << shot.second << std::endl;
    
    // std::cout << "ShotsMap:" << std::endl;
    // for (uint64_t y = 0; y < height; y++) {
    //     for (uint64_t x = 0; x < width; x++) {
    //         std::cout << (shotsMap[y][x] ? "1" : "0") << " ";
    //     }
    //     std::cout << std::endl;
    // }
}

bool Game::isShipDestroyed(const Ship& ship) const {
    uint64_t hits = 0;
    uint64_t totalHits = 0;
    
    for (uint64_t i = 0; i < ship.size; i++) {
        uint64_t x = ship.x + (ship.isVertical ? 0 : i);
        uint64_t y = ship.y + (ship.isVertical ? i : 0);
        hits += hitMap[y][x];
        totalHits++;
    }
    
    return hits == totalHits;
}

void Game::handleShot(uint64_t x, uint64_t y) {
    if (!gameStarted || isMyTurn) {
        std::cout << "failed" << std::endl;
        return;
    }

    if (x >= width || y >= height) {
        std::cout << "failed" << std::endl;
        return;
    }
    
    for (const auto& ship : ships) {
        uint64_t maxX = ship.x + (ship.isVertical ? 0 : ship.size - 1);
        uint64_t maxY = ship.y + (ship.isVertical ? ship.size - 1 : 0);
        
        if (x >= ship.x && x <= maxX && y >= ship.y && y <= maxY) {
            remainingCells--;
            hitMap[y][x] = 1;
            
            if (isShipDestroyed(ship)) {
                std::vector<std::pair<uint64_t, uint64_t>> shipCells;
                for (uint64_t i = 0; i < ship.size; i++) {
                    uint64_t sx = ship.x + (ship.isVertical ? 0 : i);
                    uint64_t sy = ship.y + (ship.isVertical ? i : 0);
                    shipCells.emplace_back(sx, sy);
                }
                markAreaAround(ship);
                if (currentStrategy) {
                    currentStrategy->syncWithShotsMap(shotsMap);
                    currentStrategy->updateShipArea(shipCells);
                }
                std::cout << "kill" << std::endl;
                // std::cout << "ShotsMap:" << std::endl;
                // for (uint64_t y = 0; y < height; y++) {
                //     for (uint64_t x = 0; x < width; x++) {
                //         std::cout << (shotsMap[y][x] ? "1" : "0") << " ";
                //     }
                //     std::cout << std::endl;
                // }
                return;
            } else {
                std::cout << "hit" << std::endl;
                // std::cout << "ShotsMap:" << std::endl;
                // for (uint64_t y = 0; y < height; y++) {
                //     for (uint64_t x = 0; x < width; x++) {
                //         std::cout << (shotsMap[y][x] ? "1" : "0") << " ";
                //     }
                //     std::cout << std::endl;
                // }
                return;
            }
        }
    }

    isMyTurn = true;
    std::cout << "miss" << std::endl;
    // std::cout << "ShotsMap:" << std::endl;
    // for (uint64_t y = 0; y < height; y++) {
    //     for (uint64_t x = 0; x < width; x++) {
    //         std::cout << (shotsMap[y][x] ? "1" : "0") << " ";
    //     }
    //     std::cout << std::endl;
    // }
}

void Game::markAreaAround(const Ship& ship) {
    uint64_t minX = ship.x;
    uint64_t maxX = ship.x + (ship.isVertical ? 0 : ship.size - 1);
    uint64_t minY = ship.y;
    uint64_t maxY = ship.y + (ship.isVertical ? ship.size - 1 : 0);
    
    uint64_t startX = minX > 0 ? minX - 1 : 0;
    uint64_t endX = std::min(maxX + 1, width - 1);
    uint64_t startY = minY > 0 ? minY - 1 : 0;
    uint64_t endY = std::min(maxY + 1, height - 1);
    
    for (uint64_t y = startY; y <= endY; y++) {
        for (uint64_t x = startX; x <= endX; x++) {
            shotsMap[y][x] = true;
        }
    }
}

bool Game::placeShipsAutomatically() {    
    const int MAX_ATTEMPTS = 100;
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (int attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {
        ships.clear();
        
        std::vector<uint64_t> shipsToPlace;
        for (int size = 4; size >= 1; size--) {
            for (uint64_t count = 0; count < warship_count[size-1]; count++) {
                shipsToPlace.push_back(size);
            }
        }
        
        std::shuffle(shipsToPlace.begin(), shipsToPlace.end(), gen);
        
        bool placementFailed = false;
        for (uint64_t size : shipsToPlace) {
            if (!tryPlaceShip(size, {})) {
                placementFailed = true;
                break;
            }
        }
        
        if (!placementFailed) {
            return true;
        }
    }
        return false;
}

bool Game::tryPlaceShip(uint64_t size, const std::vector<std::vector<int>>&) {
    std::vector<std::tuple<uint64_t, uint64_t, bool, int>> positions;
    
    if (size == 1) {
        for (uint64_t y = 0; y < height; y++) {
            for (uint64_t x = 0; x < width; x++) {
                if (isValidPlacement(x, y, size, false)) {
                    positions.emplace_back(x, y, false, 0);
                }
            }
        }
    } else {
        for (uint64_t y = 0; y < height; y++) {
            for (uint64_t x = 0; x < width; x++) {
                if (isValidPlacement(x, y, size, false)) {
                    int priority = 0;
                    if (y == 0 || y == height - 1) priority += 3;
                    if (x == 0 || x + size == width) priority += 2;
                    positions.emplace_back(x, y, false, priority);
                }
                
                if (isValidPlacement(x, y, size, true)) {
                    int priority = 0;
                    if (x == 0 || x == width - 1) priority += 3;
                    if (y == 0 || y + size == height) priority += 2;
                    positions.emplace_back(x, y, true, priority);
                }
            }
        }
    }
    
    if (positions.empty()) {
        return false;
    }
    
    if (size > 1) {
        std::sort(positions.begin(), positions.end(),
            [](const auto& a, const auto& b) { return std::get<3>(a) > std::get<3>(b); });
        
        size_t maxIndex = std::min(size_t(3), positions.size());
        size_t randomIndex = rand() % maxIndex;
        auto [x, y, vertical, _] = positions[randomIndex];
        Ship newShip(size, vertical, x, y);
        ships.push_back(newShip);
    } else {
        size_t randomIndex = rand() % positions.size();
        auto [x, y, vertical, _] = positions[randomIndex];
        Ship newShip(size, vertical, x, y);
        ships.push_back(newShip);
    }
    
    return true;
}

bool Game::isValidPlacement(uint64_t x, uint64_t y, uint64_t size, bool vertical) {
    if (vertical) {
        if (y + size > height) return false;
    } else {
        if (x + size > width) return false;
    }
    
    Ship newShip(size, vertical, x, y);
    
    return !isOverlapping(newShip, ships) && !hasAdjacentShips(newShip, ships);
}