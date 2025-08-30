#pragma once

#include <string>
#include <vector>

namespace ArgumentParser {

class Argument {
public:
    Argument();

    Argument& Default(const char* value);
    Argument& Default(int value);
    Argument& Default(bool value);

    Argument& StoreValue(std::string& value);
    Argument& StoreValue(int& value);
    Argument& StoreValue(bool& value);

    Argument& StoreValues(std::vector<std::string>& value);
    Argument& StoreValues(std::vector<int>& value);
    Argument& StoreValues(std::vector<bool>& value);

    Argument& MultiValue(int min_count_ = 0);

    Argument& Positional();

    std::string short_name;
    std::string long_name;

    std::string description;

    std::string type = "None";

    std::vector<std::string> string_values;
    std::vector<int> int_values;
    std::vector<bool> bool_values;

    std::string* string_store = nullptr;
    int* int_store = nullptr;
    bool* bool_store = nullptr;

    std::vector<std::string>* string_store_vector = nullptr;
    std::vector<int>* int_store_vector = nullptr;
    std::vector<bool>* bool_store_vector = nullptr;

    bool used = false;
    bool defaulted = false;
    bool positional = false;
    bool multivalued = false;

    int min_count = 0;
    int value_count = 0;
};

} // namespace ArgumentParser
