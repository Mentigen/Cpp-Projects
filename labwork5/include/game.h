#pragma once

#include <string>
#include <memory>
#include <vector>
#include "strategy.h"
#include "player.h"

class Game {
public:
    Game();
    ~Game();

    void createGame(const std::string& role);
    void startGame();
    void stopGame();
    bool finished();
    bool win();
    bool lose();
    void dump(const std::string& path);
    void load(const std::string& path);
    void setStrategy(const std::string& cmd);
    void setFieldHeight(const std::string& cmd);
    void setFieldWidth(const std::string& cmd);
    void setWarshipCount(uint64_t type, uint64_t count);
    void getFieldHeight();
    void getFieldWidth();
    void getWarshipCount(uint64_t type);
    void shot();
    void setResult(const std::string& result);
    void saveShipToFile(std::ofstream& file, uint64_t size, bool isVertical, uint64_t x, uint64_t y);
    bool loadShipFromFile(const std::string& line);
    void handleShot(uint64_t x, uint64_t y);
    void markAreaAsShot(uint64_t minX, uint64_t maxX, uint64_t minY, uint64_t maxY);
    void markAreaAround(const Ship& ship);  

private:
    uint64_t width;
    uint64_t height;
    uint64_t warship_count[4];
    bool gameStarted;
    std::string role; 
    std::unique_ptr<Strategy> currentStrategy;
    std::vector<Ship> ships; 
    uint64_t remainingCells; 
    bool isMyTurn;          
    std::vector<std::vector<int>> hitMap; 
    std::vector<std::vector<bool>> shotsMap; 
    bool enemyLost; 
    uint64_t enemyShipsRemaining{0}; 
    std::pair<uint64_t, uint64_t> lastShot;  

    bool isOverlapping(const Ship& newShip, const std::vector<Ship>& ships);
    bool hasAdjacentShips(const Ship& newShip, const std::vector<Ship>& ships);
    bool tryPlaceShip(uint64_t size, const std::vector<std::vector<int>>& unused);
    bool isValidPlacement(uint64_t x, uint64_t y, uint64_t size, bool vertical);
    bool placeShipsAutomatically();
    bool isShipDestroyed(const Ship& ship) const;
};
