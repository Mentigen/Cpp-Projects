#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sstream>
#include <vector>

TEST(OutTest, OutputStrings) {
    std::vector<std::string> input = {"Hello", "World", "C++"};
    std::stringstream output;
    
    AsDataFlow(input) | Out(output);
    
    ASSERT_EQ(output.str(), "Hello\nWorld\nC++\n");
}

TEST(OutTest, OutputNumbers) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream output;
    
    AsDataFlow(input) | Out(output);
    
    ASSERT_EQ(output.str(), "1\n2\n3\n4\n5\n");
}

TEST(OutTest, ChainedWithTransform) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream output;
    
    AsDataFlow(input) 
        | Transform([](int x) { return "Number: " + std::to_string(x); }) 
        | Out(output);
    
    ASSERT_EQ(output.str(), "Number: 1\nNumber: 2\nNumber: 3\nNumber: 4\nNumber: 5\n");
}
