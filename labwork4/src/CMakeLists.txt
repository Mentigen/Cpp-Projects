add_library(argparser STATIC ArgParser.cpp Argument.cpp)

target_include_directories(argparser PUBLIC ../include)