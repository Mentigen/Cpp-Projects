#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(IndexSliceTestSuite, ListIndexing) {
    std::string code = R"(
        list = [10, 20, 30, 40, 50]
        print(list[0])
        print(list[2])
        print(list[-1])
        print(list[-3])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("10") != std::string::npos);
    EXPECT_TRUE(result.find("30") != std::string::npos);
    EXPECT_TRUE(result.find("50") != std::string::npos);
    EXPECT_TRUE(result.find("30") != std::string::npos);
}

TEST(IndexSliceTestSuite, ListSlicing) {
    std::string code = R"(
        list = [10, 20, 30, 40, 50]
        print(list[0:3])
        print(list[2:])
        print(list[:2])
        print(list[:])
        print(list[-3:-1])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("[10, 20, 30]") != std::string::npos);
    EXPECT_TRUE(result.find("[30, 40, 50]") != std::string::npos);
    EXPECT_TRUE(result.find("[10, 20]") != std::string::npos);
    EXPECT_TRUE(result.find("[10, 20, 30, 40, 50]") != std::string::npos);
    EXPECT_TRUE(result.find("[30, 40]") != std::string::npos);
}

TEST(IndexSliceTestSuite, IndexOutOfBounds) {
    std::string code = R"(
        list = [10, 20, 30]
        print(list[5])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_FALSE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("Error") != std::string::npos);
    EXPECT_TRUE(result.find("bounds") != std::string::npos);
}

TEST(IndexSliceTestSuite, EmptySlice) {
    std::string code = R"(
        list = [10, 20, 30, 40, 50]
        print(list[3:1])  // Начальный индекс больше конечного
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("[]") != std::string::npos);
}
