#include <gtest/gtest.h>
#include <lib/interpreter.h>
#include <sstream>

TEST(SystemFunctionsTestSuite, StacktraceFunction) {
    std::string code = R"(
        trace = stacktrace()
        print("stacktrace called")
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    EXPECT_TRUE(result.find("stacktrace called") != std::string::npos);
}
