#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(ScopingTestSuite, NestedFunctionScoping) {
    std::string code = R"(
        outer_var = "global"
        
        function outer()
            outer_var = "outer"
            
            function inner()
                inner_var = "inner"
                return outer_var + "-" + inner_var
            end function
            
            return inner()
        end function
        
        print(outer())
        print(outer_var)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("outer-inner") != std::string::npos);
    EXPECT_TRUE(result.find("global") != std::string::npos);
}

TEST(ScopingTestSuite, LoopVariableScope) {
    std::string code = R"(
        sum = 0
        for i in range(1, 5, 1)
            sum = sum + i
        end for
        
        // i should not be accessible here
        print(sum)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "10");
}

TEST(ScopingTestSuite, FunctionParameterScope) {
    std::string code = R"(
        x = 10
        
        function test(x)
            x = x + 1
            return x
        end function
        
        print(test(5))
        print(x)  // Should still be 10
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("6") != std::string::npos);
    EXPECT_TRUE(result.find("10") != std::string::npos);
}
