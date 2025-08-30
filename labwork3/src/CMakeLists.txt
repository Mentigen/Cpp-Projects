cmake_minimum_required(VERSION 3.10)

# Сбор всех исходных файлов
file(GLOB SOURCES "*.cpp")

# Создание исполняемого файла
add_executable(labwork3 ${SOURCES})

target_include_directories(labwork3 PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
)

# Установка цели
install(TARGETS labwork3 DESTINATION bin)