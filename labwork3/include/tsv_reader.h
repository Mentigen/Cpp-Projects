#pragma once
#ifndef TSV_READER_H
#define TSV_READER_H
#include "grid.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint>
#include <string>

struct Pixel {
    int x;
    int y;
    uint64_t grains;
};

void ParsingTSV(const char *line, Pixel &pixel);

Grid LoadingTSV(const char *inputFile);

#endif // TSV_READER_H