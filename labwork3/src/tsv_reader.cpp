#include "args_parser.h"
#include "grid.h"
#include "tsv_reader.h"
#include <iostream>
#include <cstdio>

void ParsingTSV(const char* line, Pixel& pixel) {
    sscanf(line, "%d\t%d\t%llu", &pixel.x, &pixel.y, &pixel.grains);
}

Grid LoadingTSV(const char *inputFile) {
    Pixel log;
    //std::cout << "OK-1" << std::endl;
    FILE *file = fopen(inputFile, "r");
    char line[256];
    Coords coords;
    int i = 0;
    //std::cout << "OK-3" << std::endl;
    while (fgets(line, sizeof(line), file) != NULL) {
        ParsingTSV(line, log);
        LoadingCoords(&coords, log.x, log.y, i++ == 0);
    }
    //std::cout << "OK-3" << std::endl;
    //std::cout << "coords.min_x: " << coords.min_x << " coords.max_x: " << coords.max_x << " coords.min_y: " << coords.min_y << " coords.max_y: " << coords.max_y << std::endl;
    Grid grid(coords);
    //std::cout << "OK-3.1" << std::endl;
    rewind(file);
    //std::cout << "OK-4" << std::endl;
    while (fgets(line, sizeof(line), file) != NULL) {
        ParsingTSV(line, log);
        grid.Set(log.x, log.y, log.grains);
    }
    //std::cout << "OK-5" << std::endl;
    fclose(file);
    return grid;
}