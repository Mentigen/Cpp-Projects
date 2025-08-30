add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE core)
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR})

add_library(core STATIC
            parser.cpp
            game.cpp
            player.cpp
            strategy.cpp)

target_include_directories(core PUBLIC ../include)