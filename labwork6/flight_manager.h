#pragma once

#include <string>
#include <unordered_map>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <ctime>
#include <regex>
#include "city_manager.h"

class FlightManager {
private:
    std::unordered_map<std::string, nlohmann::json> memoryCache;
    std::string apiKey;
    CityManager& cityManager;

    std::string safeGetString(const nlohmann::json& json, const std::string& key, const std::string& defaultValue = "Не указано");

public:
    FlightManager(CityManager& cityManager);
    
    void addToMemoryCache(const std::string& key, const nlohmann::json& data);
    nlohmann::json getFromMemoryCache(const std::string& key);
    void saveCacheToFile(const std::string& key, const nlohmann::json& data);
    nlohmann::json readCacheFromFile(const std::string& key);
    
    bool isValidDate(const std::string& date);
    
    std::string getDateFromUser();
    std::string getCityFromUser(const std::string& prompt);
    
    cpr::Response getFlightsFromTo(const std::string& from, const std::string& to, const std::string& date);
    
    void processJsonResponse(const nlohmann::json& jsonResponse);
    void processApiResponse(const cpr::Response& response);
    
    void addNewCity();
    void listAllCities();
    
    void showMenu();
    void runSearchFlights();
};
