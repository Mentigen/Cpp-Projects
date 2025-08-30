#pragma once

#include <string>
#include <unordered_map>
#include <fstream>
#include <nlohmann/json.hpp>

class CityManager {
private:
    std::unordered_map<std::string, std::string> cityCodeMap; 
    std::unordered_map<std::string, std::string> codeNameMap;
    std::string citiesFilePath;

public:
    CityManager(const std::string& filePath = "cities.json");
    
    void loadCities();
    
    void saveCities();
    
    void addCity(const std::string& cityName, const std::string& cityCode);
    
    std::string getCodeByName(const std::string& cityName);
    
    std::string getNameByCode(const std::string& cityCode);
    
    bool cityExists(const std::string& cityName);
    
    std::unordered_map<std::string, std::string> getAllCities();
};
