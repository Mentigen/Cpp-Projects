#include <gtest/gtest.h>
#include <lib/interpreter.h>
#include <sstream>

TEST(StringFunctionsTestSuite, ReplaceFunction) {
    std::string code = R"(
        original = "Hello, world!"
        replaced = replace(original, "world", "ITMOScript")
        print(replaced)
        
        // Проверка замены нескольких вхождений
        str = "aaa"
        replaced = replace(str, "a", "b")
        print(replaced)
        
        // Проверка пустых строк
        str = "Hello"
        replaced = replace(str, "", "-")
        print(replaced)
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    
    EXPECT_TRUE(result.find("Hello, ITMOScript!") != std::string::npos);
    EXPECT_TRUE(result.find("bbb") != std::string::npos);
    EXPECT_TRUE(result.find("-H-e-l-l-o-") != std::string::npos);
}
