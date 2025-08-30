#include "city_manager.h"
#include <iostream>

CityManager::CityManager(const std::string& filePath) : citiesFilePath(filePath) {
    addCity("Питер", "c2");
    addCity("Новосибирск", "c65");
    addCity("Москва", "c213");
    
    loadCities();
}

void CityManager::loadCities() {
    std::ifstream file(citiesFilePath);
    if (!file.is_open()) {
        std::cerr << "Файл с городами не найден. Будут использованы города по умолчанию." << std::endl;
        return;
    }
    
    try {
        nlohmann::json citiesJson;
        file >> citiesJson;
        file.close();
        
        if (!citiesJson.is_object()) {
            std::cerr << "Ошибка формата файла с городами. Используем города по умолчанию." << std::endl;
            return;
        }
        
        cityCodeMap.clear();
        codeNameMap.clear();
        
        for (auto& [city, code] : citiesJson.items()) {
            if (code.is_string()) {
                std::string codeStr = code.get<std::string>();
                cityCodeMap[city] = codeStr;
                codeNameMap[codeStr] = city;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при загрузке файла с городами: " << e.what() << std::endl;
        std::cerr << "Будут использованы города по умолчанию." << std::endl;
    }
}

void CityManager::saveCities() {
    nlohmann::json citiesJson;
    
    for (const auto& [city, code] : cityCodeMap) {
        citiesJson[city] = code;
    }
    
    std::ofstream file(citiesFilePath);
    if (!file.is_open()) {
        std::cerr << "Не удалось сохранить города в файл." << std::endl;
        return;
    }
    
    file << citiesJson.dump(4);
    file.close();
}

void CityManager::addCity(const std::string& cityName, const std::string& cityCode) {
    cityCodeMap[cityName] = cityCode;
    codeNameMap[cityCode] = cityName;
}

std::string CityManager::getCodeByName(const std::string& cityName) {
    if (cityCodeMap.find(cityName) != cityCodeMap.end()) {
        return cityCodeMap[cityName];
    }
    return "";
}

std::string CityManager::getNameByCode(const std::string& cityCode) {
    if (codeNameMap.find(cityCode) != codeNameMap.end()) {
        return codeNameMap[cityCode];
    }
    return "";
}

bool CityManager::cityExists(const std::string& cityName) {
    return cityCodeMap.find(cityName) != cityCodeMap.end();
}

std::unordered_map<std::string, std::string> CityManager::getAllCities() {
    return cityCodeMap;
}
