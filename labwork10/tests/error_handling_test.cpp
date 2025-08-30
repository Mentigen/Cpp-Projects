#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(ErrorHandlingTestSuite, DivisionByZero) {
    std::string code = R"(
        result = 10 / 0
        print(result)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("Division by zero") != std::string::npos);
}

TEST(ErrorHandlingTestSuite, ModuloByZero) {
    std::string code = R"(
        result = 10 % 0
        print(result)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("Modulo by zero") != std::string::npos);
}

TEST(ErrorHandlingTestSuite, IndexOutOfBounds) {
    std::string code = R"(
        arr = [1, 2, 3]
        print(arr[5])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("Index out of bounds") != std::string::npos);
}

TEST(ErrorHandlingTestSuite, UndefinedVariable) {
    std::string code = R"(
        print(undefinedVar)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("Undefined variable") != std::string::npos);
}

TEST(ErrorHandlingTestSuite, FunctionArgumentMismatch) {
    std::string code = R"(
        function add(a, b)
            return a + b
        end function
        
        print(add(1))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("expects 2") != std::string::npos);
}
