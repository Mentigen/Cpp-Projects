#include "parser.cpp"
#include "word_counter.cpp"

int main(int argc, char** argv){
    int top;
    char* path;

    parser(argc, argv, path, top);

    words_counter(path, top);

    return 0;
}