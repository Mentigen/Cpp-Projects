#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(EdgeCasesTestSuite, EmptyList) {
    std::string code = R"(
        list = []
        print(len(list))
        
        // Add to empty list
        list = push(list, 42)
        print(list[0])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("0") != std::string::npos);
    EXPECT_TRUE(result.find("42") != std::string::npos);
}

TEST(EdgeCasesTestSuite, ComplexExpression) {
    std::string code = R"(
        result = 2 + 3 * 4 ^ 2 - 10 / 2
        print(result)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    EXPECT_TRUE(output.str().find("42") != std::string::npos ||
                output.str().find("45") !=
                    std::string::npos);
}

TEST(EdgeCasesTestSuite, StringEdgeCases) {
    std::string code = R"(
        // Empty string
        empty = ""
        print(len(empty))
        
        // String with escaped quotes
        escaped = "He said, \"Hello!\""
        print(escaped)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("0") != std::string::npos);
    EXPECT_TRUE(result.find("He said, \"Hello!\"") != std::string::npos);
}
