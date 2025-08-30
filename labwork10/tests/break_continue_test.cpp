#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(BreakContinueTestSuite, ForLoopBreak) {
    std::string code = R"(
        sum = 0
        for i in range(1, 10, 1)
            sum = sum + i
            if i == 5 then
                break
            end if
        end for
        print(sum)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "15"); 
}

TEST(BreakContinueTestSuite, ForLoopContinue) {
    std::string code = R"(
        sum = 0
        for i in range(1, 10, 1)
            if i % 2 == 0 then
                continue
            end if
            sum = sum + i
        end for
        print(sum)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "25"); 
}

TEST(BreakContinueTestSuite, WhileLoopBreak) {
    std::string code = R"(
        i = 0
        sum = 0
        while true
            i = i + 1
            sum = sum + i
            if i >= 5 then
                break
            end if
        end while
        print(sum)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "15"); 
}

TEST(BreakContinueTestSuite, WhileLoopContinue) {
    std::string code = R"(
        i = 0
        sum = 0
        while i < 10
            i = i + 1
            if i % 2 == 0 then
                continue
            end if
            sum = sum + i
        end while
        print(sum)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "25");  
}

TEST(BreakContinueTestSuite, NestedLoopBreak) {
    std::string code = R"(
        result = ""
        for i in range(1, 4, 1)
            for j in range(1, 4, 1)
                if i * j > 6 then
                    break
                end if
                result = result + to_string(i * j)
            end for
        end for
        print(result)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(),
              "123246"); 
}
