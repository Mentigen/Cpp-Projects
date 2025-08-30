#pragma once
#ifndef ARGS_PARSER_H
#define ARGS_PARSER_H

struct Arguments {
    const char *input_file;
    const char *output_dir;
    int max_iter;
    int freq;

    Arguments() : input_file(nullptr), output_dir(nullptr), max_iter(0), freq(1) {}
};

int parse_args(int argc, char **argv, Arguments* args);

#endif // ARGS_PARSER_H