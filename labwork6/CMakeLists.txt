cmake_minimum_required(VERSION 3.15)
project(RouteFinder)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавляем директорию с заголовочными файлами
include_directories(${PROJECT_SOURCE_DIR}/include)

find_package(OpenSSL REQUIRED)
set(CPR_ENABLE_SSL ON CACHE BOOL "Enable SSL support in CPR" FORCE)
include(FetchContent)

FetchContent_Declare(
  cpr
  GIT_REPOSITORY https://github.com/libcpr/cpr.git
  GIT_TAG        1.10.5
)

FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.3
)

FetchContent_MakeAvailable(cpr nlohmann_json)

add_executable(RouteFinder 
    main.cpp
    city_manager.cpp
    flight_manager.cpp
)

target_link_libraries(RouteFinder PRIVATE 
    cpr::cpr 
    nlohmann_json::nlohmann_json
    OpenSSL::SSL
    OpenSSL::Crypto)
