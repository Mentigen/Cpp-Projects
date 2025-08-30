#include "argparser.h"
#include <iostream>

namespace ArgumentParser {

ArgParser::ArgParser() {}

ArgParser::ArgParser(std::string value) { 
    name = value;
}

std::pair<std::string, std::string> SplitByEqual(const std::string& arg) {
    size_t equal_pos = arg.find('=');
    if (equal_pos != std::string::npos) {
        return {arg.substr(0, equal_pos), arg.substr(equal_pos + 1)};
    }
    return {arg, ""};
}


void ArgParser::AddHelp(const std::string& value) {
    Argument arg;
    arg.long_name = value;
    arg.type = "Help";
    Args.push_back(arg);

    std::cout << "Added argument: " << arg.long_name << std::endl;
}

void ArgParser::AddHelp(const std::string& value, const std::string& description) {
    Argument arg;
    arg.long_name = value;
    arg.type = "Help";
    arg.used = true;
    Args.push_back(arg);

    description_ = description;

    std::cout << "Added argument: " << arg.long_name << std::endl;
}

void ArgParser::AddHelp(const char& short_name, const std::string& long_name) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "Help";
    arg.used = true;
    Args.push_back(arg);

    std::cout << "Added argument: " << arg.short_name << " " << arg.long_name << std::endl;
}

void ArgParser::AddHelp(const char& short_name, const std::string& long_name, const std::string& description) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "Help";
    arg.used = true;
    Args.push_back(arg);

    description_ = description;

    std::cout << "Added argument: " << arg.short_name << " " << arg.long_name << std::endl;
}

bool ArgParser::HelpDescription() {
    std::cout << name << std::endl;
    std::cout <<  description_ << std::endl;
    std::cout << std::endl;

    for (auto& arg : Args) {
        std::cout << "-" + arg.short_name << ", --" + arg.long_name << " : " << arg.description << " ";
        std::cout << "Type: " << arg.type << " " << "Defaulted: " << arg.defaulted<< " ";
        std::cout << "Used: " << arg.used << " " << "MultiValued: " << arg.multivalued << " ";
        if (arg.multivalued) std::cout << "Min Values: " << arg.min_count << std::endl;
    }
    std::cout << "Parser will exit after this help message" << std::endl;

    return true;
}

bool ArgParser::Help() {
    HelpDescription();
    return true;
}


Argument& ArgParser::AddStringArgument(const std::string& value) {
    Argument arg;
    arg.long_name = value;
    arg.type = "String";
    Args.push_back(arg);

    std::cout << "Added argument: " << arg.long_name << std::endl;

    return Args.back();
}

Argument& ArgParser::AddStringArgument(const std::string& value, const std::string& description) {
    Argument arg;
    arg.long_name = value;
    arg.type = "String";
    Args.push_back(arg);

    arg.description = description;

    std::cout << "Added argument: " << arg.long_name << std::endl;

    return Args.back();
}

Argument& ArgParser::AddStringArgument(const char& short_name, const std::string& long_name) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "String";
    Args.push_back(arg);

    std::cout << "Added argument: " << arg.short_name << " " << arg.long_name << std::endl;

    return Args.back();
}

Argument& ArgParser::AddStringArgument(const char& short_name, const std::string& long_name, const std::string& description) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "String";
    Args.push_back(arg);

    arg.description = description;

    std::cout << "Added argument: " << arg.short_name << " " << arg.long_name << std::endl;

    return Args.back();
}

std::string ArgParser::GetStringValue(const std::string& value) {
    std::cout << "Getting..." << std::endl;
    for (Argument& arg : Args) {
        if (arg.long_name == value || arg.short_name == value) {
            std::cout << "Getting..." << std::endl;
            return arg.string_values.back();
        }
    }
    std::cerr << "Argument " << value << " not found" << std::endl;
    return "";
}

std::string ArgParser::GetStringValue(const std::string& value, int index) { 
    std::cout << "Getting..." << std::endl;
    for (Argument& arg : Args) {
        if (arg.long_name == value || arg.short_name == value) {
            std::cout << "Getting..." << std::endl;
            return arg.string_values[index];
        }
    }
    std::cerr << "Argument " << value << " not found" << std::endl;
    return "";
}


Argument& ArgParser::AddIntArgument(const std::string& value) {
    Argument arg;
    arg.long_name = value;
    arg.type = "Int";
    Args.push_back(arg);
    return Args.back();
}

Argument& ArgParser::AddIntArgument(const std::string& value, const std::string& description) {
    Argument arg;
    arg.long_name = value;
    arg.type = "Int";
    Args.push_back(arg);
    arg.description = description;
    return Args.back();
}

Argument& ArgParser::AddIntArgument(const char& short_name, const std::string& long_name) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "Int";
    Args.push_back(arg);
    return Args.back();
}

Argument& ArgParser::AddIntArgument(const char& short_name, const std::string& long_name, const std::string& description) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "Int";
    Args.push_back(arg);
    arg.description = description;
    return Args.back();
}

int ArgParser::GetIntValue(const std::string& value) {
    for (Argument& arg : Args) {
        if (arg.long_name == value || arg.short_name == value) {
            std::cout << "Getting..." << std::endl;
            return arg.int_values.back();
        }
    }
    std::cerr << "Argument " << value << " not found" << std::endl;
    return 0;
}

int ArgParser::GetIntValue(const std::string& value, int index) {
    for (Argument& arg : Args) {
        if (arg.long_name == value || arg.short_name == value) {
            std::cout << "Getting..." << std::endl;
            return arg.int_values[index];
        }
    }
    std::cerr << "Argument " << value << " not found" << std::endl;
    return 0;
}


Argument& ArgParser::AddFlag(const std::string& value) {
    Argument arg;
    arg.long_name = value;
    arg.type = "Bool";
    arg.used = true;
    Args.push_back(arg);
    return Args.back();
}

Argument& ArgParser::AddFlag(const std::string& value, const std::string& description) {
    Argument arg;
    arg.long_name = value;
    arg.type = "Bool";
    arg.used = true;
    arg.description = description;
    Args.push_back(arg);
    return Args.back();
}

Argument& ArgParser::AddFlag(const char& short_name, const std::string& long_name) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "Bool"; 
    arg.used = true; 
    Args.push_back(arg);
    return Args.back();
}

Argument& ArgParser::AddFlag(const char& short_name, const std::string& long_name, const std::string& description) {
    Argument arg;
    arg.short_name = short_name;
    arg.long_name = long_name;
    arg.type = "Bool";  
    arg.description = description;
    arg.used = true;
    Args.push_back(arg);
    return Args.back();
}

bool ArgParser::GetFlag(const std::string& value) {
    for (Argument& arg : Args) {
        if (arg.long_name == value || arg.short_name == value) {
            return arg.bool_values.back();
        }
    }
    std::cerr << "Argument " << value << " not found" << std::endl;
    return false;
}

bool ArgParser::GetFlag(const std::string& value, int index) {
    for (Argument& arg : Args) {
        if (arg.long_name == value || arg.short_name == value) {
            return arg.bool_values[index];
        }
    }
    std::cerr << "Argument " << value << " not found" << std::endl;
    return false;
}


bool ArgParser::Parse(const std::vector<std::string>& args) {
    Argument* previous_arg = nullptr;
    for (size_t i = 0; i < args.size(); i++) { 
        auto [key, value] = SplitByEqual(args[i]); 

        for (Argument& arg : Args) { 
            std::cout << "Key: " << key << " " << "Value: " << value << std::endl;
            
            if (value != "") { 
                if ("--" + arg.long_name == key || "-" + arg.short_name == key) {
                    std::cout << "Long/Short name found" << std::endl;
                    if (arg.type == "String") {
                        std::cout << "String" << std::endl;
                        arg.string_values.push_back(value);
                        arg.used = true;
                        if (arg.multivalued) {
                            if (arg.string_store_vector != nullptr) arg.string_store_vector->push_back(value);
                            arg.value_count++;
                            std::cout << "OK-2" << std::endl;
                        } else {
                            if (arg.string_store != nullptr) *arg.string_store = value;
                            arg.value_count++;
                        }
                        previous_arg = nullptr;
                        break;
                    }
                    
                    if (arg.type == "Int") { 
                        std::cout << "Integer" << std::endl;
                        int value_int = std::stoi(value); 
                        arg.int_values.push_back(value_int);
                        arg.used = true;
                        if (arg.multivalued) {
                            if (arg.int_store_vector != nullptr) arg.int_store_vector->push_back(value_int);
                            arg.value_count++;
                        } else {
                            if (arg.int_store != nullptr) *arg.int_store = value_int;
                            arg.value_count++;
                        }
                        previous_arg = nullptr;
                        break;
                    }
                    
                    std::cerr << "Invalid argument: " << key << std::endl;
                    return false;
                }
            }

            if (value == "") { 
                if ("-" + arg.short_name == key || "--" + arg.long_name == key) {
                    std::cout << "Flag found" << std::endl;
                    if (arg.type == "Bool") {
                        arg.bool_values.push_back(true);
                        arg.used = true;
                        if (arg.multivalued) {
                            if (arg.bool_store_vector != nullptr) arg.bool_store_vector->push_back(true);
                            arg.value_count++;
                        } else {
                            if (arg.bool_store != nullptr) *arg.bool_store = true;
                            arg.value_count++;
                        }
                        previous_arg = nullptr;
                        break;
                    }
                    
                    if (arg.type == "Help") {
                        HelpDescription();
                        return true;
                    }

                    previous_arg = &arg;
                    std::cout << "Last arg updated: " << (previous_arg->long_name) << std::endl;
                    break;
                }

                if (previous_arg != nullptr) {
                    std::cerr << "Error: Previous argument detected for " << key << std::endl;
                    std::cerr << "Previous argument: " << previous_arg->long_name << std::endl;
                    
                    if (previous_arg->type == "String") { 
                        std::cout << "String" << std::endl;
                        previous_arg->string_values.push_back(key);
                        previous_arg->used = true;
                        if (previous_arg->multivalued) {
                            if (previous_arg->string_store_vector != nullptr) previous_arg->string_store_vector->push_back(key);
                            previous_arg->value_count++;
                            std::cout << "OK-2" << std::endl;
                        } else {
                            if (previous_arg->string_store != nullptr) *previous_arg->string_store = key;
                            previous_arg->value_count++;
                        }
                        previous_arg = nullptr;
                        break;
                    }
                    
                    if (previous_arg->type == "Int") {
                        std::cout << "Integer" << std::endl;
                        int value_int = std::stoi(key); 
                        previous_arg->int_values.push_back(value_int);
                        previous_arg->used = true;
                        if (previous_arg->multivalued) {
                            if (previous_arg->int_store_vector != nullptr) previous_arg->int_store_vector->push_back(value_int);
                            previous_arg->value_count++;
                        } else {
                            if (previous_arg->int_store != nullptr) *previous_arg->int_store = value_int;
                            previous_arg->value_count++;
                        }
                        previous_arg = nullptr;
                        break;
                    }
                    
                    return false;
                }

                if (arg.positional) { 
                    if (key == "app") {
                        break;
                    }
                    
                    if (arg.type == "String") { 
                        arg.string_values.push_back(key);
                        arg.used = true;
                        if (arg.multivalued) {
                            if (arg.string_store_vector != nullptr) arg.string_store_vector->push_back(key);
                            arg.value_count++;
                        } else {
                            if (arg.string_store != nullptr) *arg.string_store = key;
                            arg.value_count++;
                        }
                        break;
                    }

                    if (arg.type == "Int") {  
                        int value_int = std::stoi(key); 
                        arg.int_values.push_back(value_int);
                        arg.used = true;
                        if (arg.multivalued) {
                            if (arg.int_store_vector != nullptr) arg.int_store_vector->push_back(value_int);
                            arg.value_count++;
                        } else {
                            if (arg.int_store != nullptr) *arg.int_store = value_int;
                            arg.value_count++;
                        }
                        break;
                    }
                }

                if ((key[0] == '-') && (key.size() > 1)) { 
                    auto extractChars = [](const std::string& str) -> std::vector<char> {
                        return std::vector<char>(str.begin() + 1, str.end());
                    };

                    std::vector<char> chars = extractChars(key);

                    for(char c : chars) {
                        for (Argument& arg : Args) {
                            if (arg.short_name[0] == c) {
                                std::cout << "MultiFlag found" << std::endl;
                                if (arg.type == "Bool") {
                                    arg.bool_values.push_back(true);
                                    arg.used = true;
                                    if (arg.multivalued) {
                                        if (arg.bool_store_vector != nullptr) arg.bool_store_vector->push_back(true);
                                        arg.value_count++;
                                    } else {
                                        if (arg.bool_store != nullptr) *arg.bool_store = true;
                                        arg.value_count++;
                                    }
                                    break;
                                }
                            }
                        } 
                    }
                }
            }
        }
    }

    for (Argument& arg : Args) {
        if (!arg.defaulted && !arg.used) {
            std::cerr << "Argument " << arg.long_name << " is required" << std::endl;
            return false;
        }

        if (arg.multivalued) {
            if (arg.value_count < arg.min_count) {
                std::cerr << "Argument " << arg.long_name << " requires at least " << arg.min_count << " values" << std::endl;
                return false;
            }
        }
    }
    return true;
}

} // namespace ArgumentParser
