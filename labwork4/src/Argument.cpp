#include "argument.h"
#include <iostream>

namespace ArgumentParser {

Argument::Argument() {}

Argument& Argument::Default(const char* value) {
    std::cout << "Defaulting_string " << value << " to " << long_name << std::endl;
    std::cout << "Type: " << type << std::endl;
    string_values.push_back(value);
    defaulted = true;
    used = true;
    return *this;
}

Argument& Argument::Default(int value) {
    std::cout << "Defaulting_int " << value << " to " << long_name << std::endl;
    std::cout << "Type: " << type << std::endl;
    int_values.push_back(value);
    defaulted = true;
    used = true;
    return *this;
}

Argument& Argument::Default(bool value) {
    std::cout << "Defaulting_bool " << value << " to " << long_name << std::endl;
    std::cout << "Type: " << type << std::endl;
    bool_values.push_back(value);
    defaulted = true;
    used = true;
    return *this;
}

Argument& Argument::StoreValue(std::string& value) {
    string_store = &value;
    return *this;
}

Argument& Argument::StoreValue(int& value) {
    int_store = &value;
    return *this;
}

Argument& Argument::StoreValue(bool& value) {
    bool_store = &value;
    return *this;
}

Argument& Argument::StoreValues(std::vector<std::string>& value) {
    string_store_vector = &value;
    return *this;
}

Argument& Argument::StoreValues(std::vector<int>& value) {
    int_store_vector = &value;
    return *this;
}

Argument& Argument::StoreValues(std::vector<bool>& value) {
    bool_store_vector = &value;
    return *this;
}

Argument& Argument::MultiValue(int min_count_) {
    multivalued = true;
    min_count = min_count_;
    return *this;
}

Argument& Argument::Positional() {
    positional = true;
    return *this;
}

} // namespace ArgumentParser
