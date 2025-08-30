#include "tsv_reader.h"
#include "args_parser.h"
#include "grid.h"
#include "writeBMP.h"
#include "sandpile.h"
#include <iostream> 
#include <cstdio>

int main(int argc, char** argv) {
    std::cout << "OK-1" << std::endl;
    Arguments args;
    if (parse_args(argc, argv, &args) != 0) {
        std::cerr << "Failed to parse arguments" << std::endl;
        return -1;
    };

    Grid grid = LoadingTSV(args.input_file);

    Sandpile sandpile;
    BMP BMP;

    sandpile.simulate(grid, args.max_iter, args.freq, args.output_dir, BMP);

    return 0;
}