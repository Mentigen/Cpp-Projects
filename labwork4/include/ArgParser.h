#pragma once

#include "argument.h"
#include <string>
#include <vector>

namespace ArgumentParser {

class ArgParser {
public:
    ArgParser();
    ArgParser(std::string value);
    
    std::string name;
    std::string description_;

    Argument& AddStringArgument(const std::string& value);
    Argument& AddStringArgument(const std::string& value, const std::string& description);
    Argument& AddStringArgument(const char& short_name, const std::string& long_name);
    Argument& AddStringArgument(const char& short_name, const std::string& long_name, const std::string& description);
    std::string GetStringValue(const std::string& value);
    std::string GetStringValue(const std::string& value, int index);

    Argument& AddIntArgument(const std::string& value);
    Argument& AddIntArgument(const std::string& value, const std::string& description);
    Argument& AddIntArgument(const char& short_name, const std::string& long_name);
    Argument& AddIntArgument(const char& short_name, const std::string& long_name, const std::string& description);
    int GetIntValue(const std::string& value);
    int GetIntValue(const std::string& value, int index);

    Argument& AddFlag(const std::string& value);
    Argument& AddFlag(const std::string& value, const std::string& description);
    Argument& AddFlag(const char& short_name, const std::string& long_name);
    Argument& AddFlag(const char& short_name, const std::string& long_name, const std::string& description);
    bool GetFlag(const std::string& value);
    bool GetFlag(const std::string& value, int index);

    void AddHelp(const std::string& value);
    void AddHelp(const std::string& value, const std::string& description);
    void AddHelp(const char& short_name, const std::string& long_name);
    void AddHelp(const char& short_name, const std::string& long_name, const std::string& description);
    bool HelpDescription();
    bool Help();

    bool Parse(const std::vector<std::string>& args);

    std::vector<Argument> Args;
};

} // namespace ArgumentParser
