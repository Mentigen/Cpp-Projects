#include "args_parser.h"
#include <iostream>
#include <cstring>

int parse_args(int argc, char* argv[], Arguments* args) {
    if (argc == 1) {
        std::cerr << "No arguments" << std::endl;
        return -1;
    }

    for (int i = 1; i < argc; ++i) {
        const char* arg = argv[i];

        if ((strcmp(arg, "-i") == 0) || (strcmp(arg, "--input") == 0)) {
            if (i + 1 < argc) {
                args->input_file = argv[++i];
            } else {
                std::cerr << "No input file specified" << std::endl;
                return -1;
            }
        }

        else if ((strcmp(arg, "-o") == 0) || (strcmp(arg, "--output") == 0)) {
            if (i + 1 < argc) {
                args->output_dir = argv[++i];
            } else {
                std::cerr << "No output file specified" << std::endl;
                return -1;
            }
        }

        else if ((strcmp(arg, "-m") == 0) || (strcmp(arg, "--max-iter") == 0)) {
            if (i + 1 < argc) {
                args->max_iter = 0;
                const char* iter_str = argv[++i];

                int j = 0;
                while (iter_str[j] >= '0' && iter_str[j] <= '9') {
                    args->max_iter = args->max_iter * 10 + (iter_str[j++] - '0');
                }
                if (iter_str[j] != '\0') {
                    std::cerr << "Invalid max iter value" << std::endl;
                    return -1;
                }
            } else {
                std::cerr << "No max iter value specified" << std::endl;
                return -1;
            }
        }

        else if ((strcmp(arg, "-f") == 0) || (strcmp(arg, "--freq") == 0)) {
            if (i + 1 < argc) {
                args->freq = 0;
                const char* freq_str = argv[++i];

                int j = 0;
                while (freq_str[j] >= '0' && freq_str[j] <= '9') {
                    args->freq = args->freq * 10 + (freq_str[j++] - '0');
                }
                if (freq_str[j] != '\0') {
                    std::cerr << "Invalid freq value" << std::endl;
                    return -1;
                }
            } else {
                std::cerr << "No freq value specified" << std::endl;
                return -1;
            }
        }

        else {
            std::cerr << "Unknown argument: " << arg << std::endl;
        }
    }

    if (args->input_file == nullptr) {
        std::cerr << "No input file specified" << std::endl;
        return -1;
    }
    if (args->output_dir == nullptr) {
        std::cerr << "No output file specified" << std::endl;
        return -1;
    }
    if (args->max_iter <= 0) {
        std::cerr << "Invalid max iter value" << std::endl;
        return -1;
    }
    if (args->freq < 0) {
        std::cerr << "Invalid freq value" << std::endl;
        return -1;
    }

    return 0;
}