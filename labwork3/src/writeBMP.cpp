#include "writeBMP.h"
#include "grid.h"
#include <iostream>
#include <fstream>
#include <cstdint>

void BMP::WriteBMP(Grid &grid, const char *output_dir, int iter) {
    int width = (grid.max_x - grid.min_x + 1);
    int height = (grid.max_y - grid.min_y + 1);
    int row_size = ((width + 1) / 2 + 3) & ~3;
    int image_size = row_size * height;

    BMP_file_header file_header;
    BMP_info_header info_header;

    file_header.file_type = 0x4D42; // "BM"
    file_header.file_size = sizeof(BMP_file_header) + sizeof(BMP_info_header) + 16 * 4 + image_size;
    file_header.reserved1 = 0;
    file_header.reserved2 = 0;
    file_header.offset_data = sizeof(BMP_file_header) + sizeof(BMP_info_header) + 16 * 4;

    info_header.size = sizeof(BMP_info_header);
    info_header.width = width;
    info_header.height = height;
    info_header.planes = 1;
    info_header.bit_count = 4;
    info_header.compression = 0;
    info_header.size_image = image_size;
    info_header.x_pixels_per_meter = 2835;
    info_header.y_pixels_per_meter = 2835;
    info_header.colors_used = 16;
    info_header.colors_important = 0;

    char filename[256];
    snprintf(filename, sizeof(filename), "%s/Iteration_%d.bmp", output_dir, iter);
    std::ofstream output_file(filename/*, std::ios::out | std::ios::binary*/);
    if (!output_file.is_open())
    {
        std::cerr << "File could not be opened" << std::endl;
        return;
    }

    output_file.write(reinterpret_cast<char *>(&file_header), sizeof(file_header));
    output_file.write(reinterpret_cast<char *>(&info_header), sizeof(info_header));

    uint8_t colors[5][4] = {
        {255, 255, 255, 0}, // Белый (0 песчинок)
        {0, 255, 0, 0},     // Зеленый (1 песчинка)
        {128, 0, 128, 0},   // Фиолетовый (2 песчинки)
        {255, 255, 0, 0},   // Желтый (3 песчинки)
        {0, 0, 0, 0}        // Черный (> 3 песчинок)
    };

    for (int i = 0; i < 5; ++i) {
        output_file.put(colors[i][2]);
        output_file.put(colors[i][1]);
        output_file.put(colors[i][0]);
        output_file.put(colors[i][3]);
    }

    for (int i = 5; i < 16; ++i) {
        output_file.put(0);
        output_file.put(0);
        output_file.put(0);
        output_file.put(0);
    }

    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; x += 2) {
            
            uint8_t pixel1 = grid.Get(grid.min_x + x, grid.min_x + y);
            uint8_t pixel2 = (x + 1 < width) ? grid.Get(grid.min_x + x + 1, grid.min_x + y) : 0;

            pixel1 = pixel1 * (pixel1 <= 3) + 4 * (pixel1 > 3);
            pixel2 = pixel2 * (pixel2 <= 3) + 4 * (pixel2 > 3);

            uint8_t byte = (pixel1 << 4) | (pixel2 & 0xF);
            output_file.put(byte);
        }
        for (int p = 0; p < row_size - (width + 1) / 2; ++p) {
            output_file.put(0);
        }
    }

    output_file.close();
    std::cout << "BMP successfully written as " << filename << std::endl;
}