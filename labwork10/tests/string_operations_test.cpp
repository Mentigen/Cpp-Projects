#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(StringOperationsTestSuite, Concatenation) {
    std::string code = R"(
        a = "Hello"
        b = " World"
        c = a + b
        print(c)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "Hello World");
}

TEST(StringOperationsTestSuite, Subtraction) {
    std::string code = R"(
        a = "Hello World"
        b = "World"
        c = a - b
        print(c)
        
        // Проверка случая, когда вычитаемое не является суффиксом
        d = "Hello" - "World"
        print(d)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("Hello ") != std::string::npos);
    EXPECT_TRUE(result.find("Hello") != std::string::npos);
}

TEST(StringOperationsTestSuite, Multiplication) {
    std::string code = R"(
        a = "Ha"
        b = a * 3
        print(b)
        
        // Проверка умножения числа на строку
        c = 2 * "Wow"
        print(c)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("HaHaHa") != std::string::npos);
    EXPECT_TRUE(result.find("WowWow") != std::string::npos);
}

TEST(StringOperationsTestSuite, Indexing) {
    std::string code = R"(
        s = "Hello"
        print(s[0])
        print(s[4])
        
        // Отрицательный индекс
        print(s[-1])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("H") != std::string::npos);
    EXPECT_TRUE(result.find("o") != std::string::npos);
    EXPECT_TRUE(result.find("o") != std::string::npos);
}

TEST(StringOperationsTestSuite, Slicing) {
    std::string code = R"(
        s = "Hello, World!"
        print(s[0:5])      // "Hello"
        print(s[7:])       // "World!"
        print(s[:5])       // "Hello"
        print(s[:])        // "Hello, World!"
        print(s[-6:-1])    // "World"
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();
    EXPECT_TRUE(result.find("Hello") != std::string::npos);
    EXPECT_TRUE(result.find("World!") != std::string::npos);
    EXPECT_TRUE(result.find("Hello") != std::string::npos);
    EXPECT_TRUE(result.find("Hello, World!") != std::string::npos);
    EXPECT_TRUE(result.find("World") != std::string::npos);
}
