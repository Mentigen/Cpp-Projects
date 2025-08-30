#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(WriteTest, Write) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, '|');
    ASSERT_EQ(file_emulator.str(), "1|2|3|4|5|");
}

TEST(WriteTest, WriteWithNewline) {
    std::vector<std::string> input = {"Hello", "World", "C++"};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, '\n');
    ASSERT_EQ(file_emulator.str(), "Hello\nWorld\nC++\n");
}

TEST(WriteTest, WriteEmpty) {
    std::vector<std::string> input;
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, ',');
    ASSERT_EQ(file_emulator.str(), "");
}

TEST(WriteTest, WriteWithTransform) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) 
        | Transform([](int x) { return x * 10; }) 
        | Write(file_emulator, ' ');
    ASSERT_EQ(file_emulator.str(), "10 20 30 ");
}
