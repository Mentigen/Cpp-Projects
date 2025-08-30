#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(NilComparisonTestSuite, EqualityWithNil) {
    std::string code = R"(
        a = nil
        print(a == nil)
        
        b = 42
        print(b == nil)
        
        c = "Hello"
        print(c == nil)
        
        d = nil
        print(d == nil)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
    EXPECT_TRUE(result.find("false") != std::string::npos);
}

TEST(NilComparisonTestSuite, InequalityWithNil) {
    std::string code = R"(
        a = nil
        print(a != nil)
        
        b = 42
        print(b != nil)
        
        c = "Hello"
        print(c != nil)
        
        d = nil
        print(d != nil)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
    EXPECT_TRUE(result.find("false") != std::string::npos);
}

TEST(NilComparisonTestSuite, OperationsWithNil) {
    std::string code = R"(
        x = nil
        
        function safe_print(val)
            if val == nil then
                print("nil value")
            else
                print(val)
            end if
        end function
        
        safe_print(x)
        
        // Присваивание nil
        y = 42
        safe_print(y)
        y = nil
        safe_print(y)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("nil value") != std::string::npos);
    EXPECT_TRUE(result.find("42") != std::string::npos);
}

TEST(NilComparisonTestSuite, FunctionsReturningNil) {
    std::string code = R"(
        function return_nil()
            return nil
        end function
        
        result = return_nil()
        print(result == nil)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("true") != std::string::npos);
}
