#include <iostream>
#include <fstream>
#include <cstring>

const int MAX_WORDS_ = 1024;

bool parser(int argc, char** argv, char*& path, int& top) {
    for (int i = 0; i < argc; i++){
        if (std::strcmp(argv[i], "--input") == 0) {
            path = argv[++i];
            if (path == NULL) {
                std::cerr << "Error: input path is null" << std::endl;
                return 1;
            }
        }
        if (std::strcmp(argv[i], "--top") == 0) {
            top = std::atoi(argv[++i]);
            if (top > MAX_WORDS_) {
                top = MAX_WORDS_;
                std::cerr << "Warning: top value is too high, set to " << MAX_WORDS_ << std::endl;
            } else if (top < 1) {
                top = 1;
                std::cerr << "Warning: top value is too low, set to 1" << std::endl;
            }
        }
    }
    return 0;
}
