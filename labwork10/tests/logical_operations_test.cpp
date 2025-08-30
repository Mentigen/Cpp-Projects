#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(LogicalOperationsTestSuite, AndOperator) {
    std::string code = R"(
        print(true and true)
        print(true and false)
        print(false and true)
        print(false and false)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
    EXPECT_TRUE(result.find("false") != std::string::npos);
}

TEST(LogicalOperationsTestSuite, OrOperator) {
    std::string code = R"(
        print(true or true)
        print(true or false)
        print(false or true)
        print(false or false)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
    EXPECT_TRUE(result.find("false") != std::string::npos);
}

TEST(LogicalOperationsTestSuite, NotOperator) {
    std::string code = R"(
        print(not true)
        print(not false)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("false") != std::string::npos);
    EXPECT_TRUE(result.find("true") != std::string::npos);
}

TEST(LogicalOperationsTestSuite, ComplexLogicalExpressions) {
    std::string code = R"(
        print((true and false) or true)
        print(not (true and true))
        print(not false or false)
        print((not false) and (not false))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
    EXPECT_TRUE(result.find("false") != std::string::npos);
}

TEST(LogicalOperationsTestSuite, ShortCircuitEvaluation) {
    std::string code = R"(
        function side_effect()
            print("side_effect called")
            return true
        end function
        
        // Должен вызвать side_effect
        false or side_effect()
        
        // Не должен вызвать side_effect
        true and side_effect()
        
        // Не должен вызвать side_effect
        true or side_effect()
        
        // Должен вызвать side_effect
        false and side_effect()
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    size_t count = 0;
    size_t pos = 0;
    std::string search = "side_effect called";

    while ((pos = result.find(search, pos)) != std::string::npos) {
        count++;
        pos += search.length();
    }

    EXPECT_EQ(count, 2);
}
