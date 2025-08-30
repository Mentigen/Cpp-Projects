#include <gtest/gtest.h>
#include <lib/interpreter.h>
#include <sstream>

TEST(CompoundAssignmentTestSuite, PlusEquals) {
    std::string code = R"(
        a = 5
        a += 3
        print(a)
    )";

    std::string expected = "8";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(CompoundAssignmentTestSuite, MinusEquals) {
    std::string code = R"(
        a = 10
        a -= 4
        print(a)
    )";

    std::string expected = "6";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(CompoundAssignmentTestSuite, MultiplyEquals) {
    std::string code = R"(
        a = 3
        a *= 4
        print(a)
    )";

    std::string expected = "12";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(CompoundAssignmentTestSuite, DivideEquals) {
    std::string code = R"(
        a = 20
        a /= 5
        print(a)
    )";

    std::string expected = "4";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(CompoundAssignmentTestSuite, ModuloEquals) {
    std::string code = R"(
        a = 17
        a %= 5
        print(a)
    )";

    std::string expected = "2";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}

TEST(CompoundAssignmentTestSuite, PowerEquals) {
    std::string code = R"(
        a = 2
        a ^= 3
        print(a)
    )";

    std::string expected = "8";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), expected);
}
