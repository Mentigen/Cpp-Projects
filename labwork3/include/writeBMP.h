#pragma once

#ifndef WRITEBMP_H
#define WRITEBMP_H

#include "grid.h"
#include <cstdint>

#pragma pack(push, 1)

class BMP {
    public:

    void BMP::WriteBMP(Grid &grid, const char *output_dir, int iter);

    struct BMP_file_header {
        uint16_t file_type;
        uint32_t file_size;
        uint16_t reserved1;
        uint16_t reserved2;
        uint32_t offset_data;
    };

    struct BMP_info_header {
        uint32_t size;
        int32_t width;
        int32_t height;
        uint16_t planes;
        uint16_t bit_count;
        uint32_t compression;
        uint32_t size_image;
        int32_t x_pixels_per_meter;
        int32_t y_pixels_per_meter;
        uint32_t colors_used;
        uint32_t colors_important;
    };

};

#pragma pack(pop)

#endif // WRITEBMP_H