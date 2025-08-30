#include <gtest/gtest.h>
#include <lib/interpreter.h>
#include <sstream>
#include <cmath>

TEST(StdlibTestSuite, MathFunctions) {
    std::string code = R"(
        // Тесты для abs
        print(abs(-5))
        print(abs(3.14))
        
        // Тесты для ceil/floor/round
        print(ceil(3.14))
        print(floor(3.99))
        print(round(3.49))
        print(round(3.51))
        
        // Тесты для sqrt
        print(sqrt(16))
        print(sqrt(2))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    
    EXPECT_TRUE(result.find("5") != std::string::npos);
    EXPECT_TRUE(result.find("3.14") != std::string::npos);
    EXPECT_TRUE(result.find("4") != std::string::npos);
    EXPECT_TRUE(result.find("3") != std::string::npos);
    EXPECT_TRUE(result.find(std::to_string(std::sqrt(2)).substr(0, 4)) != std::string::npos);
}

TEST(StdlibTestSuite, StringFunctions) {
    std::string code = R"(
        // Тесты для len
        print(len("Hello"))
        
        // Тесты для lower/upper
        print(lower("HELLO"))
        print(upper("hello"))
        
        // Тесты для split/join
        s = "a,b,c"
        parts = split(s, ",")
        print(len(parts))
        print(parts[0])
        print(parts[1])
        print(parts[2])
        
        joined = join(parts, "-")
        print(joined)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    
    EXPECT_TRUE(result.find("5") != std::string::npos); 
    EXPECT_TRUE(result.find("hello") != std::string::npos); 
    EXPECT_TRUE(result.find("HELLO") != std::string::npos); 
    EXPECT_TRUE(result.find("3") != std::string::npos); 
    EXPECT_TRUE(result.find("a") != std::string::npos); 
    EXPECT_TRUE(result.find("b") != std::string::npos);
    EXPECT_TRUE(result.find("c") != std::string::npos);
    EXPECT_TRUE(result.find("a-b-c") != std::string::npos); 
}

TEST(StdlibTestSuite, PrintlnFunction) {
    std::string code = R"(
        println("Hello")
        println(42)
        println(true)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    
    EXPECT_TRUE(result.find("Hello\n") != std::string::npos);
    EXPECT_TRUE(result.find("42\n") != std::string::npos);
    EXPECT_TRUE(result.find("true\n") != std::string::npos);
}
