#include <iostream>
#include "city_manager.h"
#include "flight_manager.h"

int main() {
    std::setlocale(LC_ALL, "Russian");
    
    CityManager cityManager;
    
    FlightManager flightManager(cityManager);
    
    flightManager.showMenu();
    
    return 0;
}
