#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(RegressionTestSuite, StringPrintingQuotes) {
    std::string code = R"(
        // Boolean strings should print without quotes
        print(true)
        print(false)
        
        // Regular strings should print with quotes
        print("Hello")
        
        // Ensure strings in variables work correctly
        s = "World"
        print(s)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
    EXPECT_FALSE(result.find("\"true\"") != std::string::npos);

    EXPECT_TRUE(result.find("\"Hello\"") != std::string::npos);
    EXPECT_TRUE(result.find("\"World\"") != std::string::npos);
}

TEST(RegressionTestSuite, ForLoopVariableScoping) {
    // Test for the loop variable scoping issue we fixed
    std::string code = R"(
        i = 100
        sum = 0
        for i in range(1, 6, 1)
            sum = sum + i
        end for
        
        print(sum)  // Should be 15 (1+2+3+4+5)
        print(i)    // Should be 100 (original value restored)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("15") != std::string::npos);
    EXPECT_TRUE(result.find("100") != std::string::npos);
}