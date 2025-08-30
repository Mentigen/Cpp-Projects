#include "flight_manager.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

std::string FlightManager::safeGetString(const nlohmann::json& json, const std::string& key, const std::string& defaultValue) {
    if (json.contains(key) && !json[key].is_null() && json[key].is_string()) {
        return json[key].get<std::string>();
    }
    return defaultValue;
}

FlightManager::FlightManager(CityManager& cityMgr) : cityManager(cityMgr) {
    char* apiKeyEnv = std::getenv("YANDEX_RASP_API_KEY");
    if (apiKeyEnv != nullptr) {
        apiKey = std::string(apiKeyEnv);
    } else {
        std::cerr << "ОШИБКА: Переменная окружения YANDEX_RASP_API_KEY не найдена!" << std::endl;
        std::cerr << "Установите переменную окружения с вашим API ключом Яндекс Расписания." << std::endl;
        exit(1);
    }
}

void FlightManager::addToMemoryCache(const std::string& key, const nlohmann::json& data) {
    memoryCache[key] = data;
}

nlohmann::json FlightManager::getFromMemoryCache(const std::string& key) {
    if (memoryCache.find(key) != memoryCache.end()) {
        return memoryCache[key];
    }
    return nlohmann::json();
}

void FlightManager::saveCacheToFile(const std::string& key, const nlohmann::json& data) {
    nlohmann::json cacheData;
    cacheData["timestamp"] = std::time(0);
    cacheData["data"] = data;

    std::ofstream outFile("./cache_" + key + ".json");
    outFile << cacheData.dump(4);
}

nlohmann::json FlightManager::readCacheFromFile(const std::string& key) {
    std::ifstream inFile("./cache_" + key + ".json");
    if (inFile) {
        nlohmann::json cachedData;
        inFile >> cachedData;

        if (cachedData.contains("timestamp") && !cachedData["timestamp"].is_null()) {
            std::time_t timestamp = cachedData["timestamp"].get<std::time_t>();
            std::time_t currentTime = std::time(0);

            if (currentTime - timestamp > 86400) {
                std::cout << "Данные устарели, делаем новый запрос." << std::endl;
                return nlohmann::json();
            }
            
            if (cachedData.contains("data") && !cachedData["data"].is_null()) {
                return cachedData["data"];
            }
        }
    }
    return nlohmann::json();
}

bool FlightManager::isValidDate(const std::string& date) {
    std::regex datePattern(R"(\d{4}-\d{2}-\d{2})");
    return std::regex_match(date, datePattern);
}

std::string FlightManager::getDateFromUser() {
    std::string date;
    std::cout << "Введите дату в формате YYYY-MM-DD: ";
    std::cin >> date;

    if (!isValidDate(date)) {
        std::cerr << "Ошибка! Неверный формат даты." << std::endl;
        exit(1);
    }
    return date;
}

std::string FlightManager::getCityFromUser(const std::string& prompt) {
    std::string city;
    std::cout << prompt;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, city);
    
    while (!cityManager.cityExists(city)) {
        std::cout << "Город не найден в базе. Доступные города:" << std::endl;
        listAllCities();
        std::cout << "Введите название города из списка или добавьте новый (введите 'new'): ";
        std::getline(std::cin, city);
        
        if (city == "new") {
            addNewCity();
            std::cout << prompt;
            std::getline(std::cin, city);
        }
    }
    
    return city;
}

cpr::Response FlightManager::getFlightsFromTo(const std::string& from, const std::string& to, const std::string& date) {
    return cpr::Get(
        cpr::Url{"https://api.rasp.yandex.net/v3.0/search/"},
        cpr::Parameters{
            {"from", from},
            {"to", to},
            {"format", "json"},
            {"lang", "ru_RU"},
            {"apikey", apiKey},
            {"date", date},
            {"limit", "100"}
        }
    );
}

void FlightManager::processJsonResponse(const nlohmann::json& jsonResponse) {
    if (!jsonResponse.contains("segments") || jsonResponse["segments"].empty()) {
        std::cout << "Маршруты не найдены." << std::endl;
        return;
    }
    
    std::cout << "Найдено маршрутов: " << jsonResponse["segments"].size() << "\n";

    for (const auto& segment : jsonResponse["segments"]) {
        std::string transport = "Неизвестно";
        std::string route_title = "Не указано";
        std::string vehicle = "Не указано";
        std::string departure = "Не указано";
        std::string arrival = "Не указано";
        std::string departure_station = "Не указано";
        std::string arrival_station = "Не указано";
        std::string departure_terminal = "Не указано";
        std::string arrival_terminal = "Не указано";
        int duration = 0;
        bool has_transfers = false;

        if (segment.contains("thread") && !segment["thread"].is_null()) {
            transport = safeGetString(segment["thread"], "transport_type", "Неизвестно");
            route_title = safeGetString(segment["thread"], "title", "Не указано");
            vehicle = safeGetString(segment["thread"], "vehicle", "Не указано");
        }

        departure = safeGetString(segment, "departure", "Не указано");
        arrival = safeGetString(segment, "arrival", "Не указано");
        
        if (segment.contains("duration") && !segment["duration"].is_null() && segment["duration"].is_number()) {
            duration = segment["duration"].get<int>();
        }

        if (segment.contains("from") && !segment["from"].is_null()) {
            departure_station = safeGetString(segment["from"], "title", "Не указано");
        }

        if (segment.contains("to") && !segment["to"].is_null()) {
            arrival_station = safeGetString(segment["to"], "title", "Не указано");
        }

        departure_terminal = safeGetString(segment, "departure_terminal", "Не указано");
        arrival_terminal = safeGetString(segment, "arrival_terminal", "Не указано");
        
        if (segment.contains("has_transfers") && !segment["has_transfers"].is_null() && segment["has_transfers"].is_boolean()) {
            has_transfers = segment["has_transfers"].get<bool>();
        }

        std::cout << "\nМаршрут: " << route_title << "\n";
        std::cout << "Вид транспорта: " << transport << "\n";
        std::cout << "Транспорт: " << vehicle << "\n";
        std::cout << "Отправление: " << departure_station << " в " << departure << "\n";
        std::cout << "Терминал отправления: " << departure_terminal << "\n";
        std::cout << "Прибытие: " << arrival_station << " в " << arrival << "\n";
        std::cout << "Терминал прибытия: " << arrival_terminal << "\n";
        std::cout << "Длительность: " << duration << " сек (" << (duration / 60) << " мин)\n";
        std::cout << "Пересадки: " << (has_transfers ? "Да" : "Нет") << "\n";

        std::cout << "--------------------------------\n";
    }
}

void FlightManager::processApiResponse(const cpr::Response& response) {
    if (response.status_code != 200) {
        std::cerr << "Ошибка! Невозможно получить данные. Статус-код: " << response.status_code << std::endl;
        return;
    }
    
    nlohmann::json jsonResponse;
    if (!response.text.empty()) {
        jsonResponse = nlohmann::json::parse(response.text);
        processJsonResponse(jsonResponse);
    } else {
        std::cerr << "Получен пустой ответ от API" << std::endl;
    }
}

void FlightManager::addNewCity() {
    std::string cityName, cityCode;
    
    std::cout << "Введите название города: ";
    std::getline(std::cin, cityName);
    
    std::cout << "Введите код города (например, c2 для Санкт-Петербурга): ";
    std::getline(std::cin, cityCode);
    
    cityManager.addCity(cityName, cityCode);
    cityManager.saveCities();
    
    std::cout << "Город " << cityName << " с кодом " << cityCode << " успешно добавлен.\n";
}

void FlightManager::listAllCities() {
    auto cities = cityManager.getAllCities();
    for (const auto& [name, code] : cities) {
        std::cout << name << " (" << code << ")" << std::endl;
    }
}

void FlightManager::showMenu() {
    int choice;
    do {
        std::cout << "\n==== Меню ====\n";
        std::cout << "1. Поиск рейсов\n";
        std::cout << "2. Добавить новый город\n";
        std::cout << "3. Показать список городов\n";
        std::cout << "4. Выход\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                runSearchFlights();
                break;
            case 2:
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                addNewCity();
                break;
            case 3:
                listAllCities();
                break;
            case 4:
                std::cout << "Выход из программы.\n";
                break;
            default:
                std::cout << "Неверный выбор. Попробуйте снова.\n";
                break;
        }
    } while (choice != 4);
}

void FlightManager::runSearchFlights() {
    std::string date = getDateFromUser();
    std::string fromCity = getCityFromUser("Введите город отправления: ");
    std::string toCity = getCityFromUser("Введите город назначения: ");
    
    std::string fromCode = cityManager.getCodeByName(fromCity);
    std::string toCode = cityManager.getCodeByName(toCity);
    
    std::string cacheKey = fromCode + "-" + toCode + "-" + date;
    
    nlohmann::json cachedData = getFromMemoryCache(cacheKey);
    if (!cachedData.is_null()) {
        std::cout << "Данные из кэша в памяти:\n";
        processJsonResponse(cachedData);
    } else {
        cachedData = readCacheFromFile(cacheKey);
        if (!cachedData.is_null()) {
            std::cout << "Данные из кэша на диске:\n";
            processJsonResponse(cachedData);
        } else {
            std::cout << "Запрашиваем данные от API...\n";
            cpr::Response response = getFlightsFromTo(fromCode, toCode, date);
            
            if (response.status_code == 200 && !response.text.empty()) {
                processApiResponse(response);
                try {
                    nlohmann::json responseData = nlohmann::json::parse(response.text);
                    addToMemoryCache(cacheKey, responseData);
                    saveCacheToFile(cacheKey, responseData);
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка при парсинге ответа: " << e.what() << std::endl;
                }
            } else {
                processApiResponse(response);
            }
        }
    }
}
