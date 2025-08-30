#include <gtest/gtest.h>
#include <lib/interpreter.h>
#include <sstream>

TEST(ListFunctionsTestSuite, RangeFunction) {
    std::string code = R"(
        numbers = range(1, 6, 1)
        print(len(numbers))
        print(numbers[0])
        print(numbers[4])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    EXPECT_TRUE(result.find("5") != std::string::npos);
    EXPECT_TRUE(result.find("1") != std::string::npos);
    EXPECT_TRUE(result.find("5") != std::string::npos);
}

TEST(ListFunctionsTestSuite, PushAndPopFunctions) {
    std::string code = R"(
        list = [1, 2, 3]
        list = push(list, 4)
        print(len(list))
        print(list[3])
        
        last = pop(list)
        print(last)
        print(len(list))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    EXPECT_TRUE(result.find("4") != std::string::npos);
    EXPECT_TRUE(result.find("3") != std::string::npos);
}

TEST(ListFunctionsTestSuite, InsertAndRemoveFunctions) {
    std::string code = R"(
        list = [1, 2, 4]
        list = insert(list, 2, 3)
        print(list[0])
        print(list[1])
        print(list[2])
        print(list[3])
        
        list = remove(list, 0)
        print(len(list))
        print(list[0])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    EXPECT_TRUE(result.find("1") != std::string::npos);
    EXPECT_TRUE(result.find("2") != std::string::npos);
    EXPECT_TRUE(result.find("3") != std::string::npos);
    EXPECT_TRUE(result.find("4") != std::string::npos);
    EXPECT_TRUE(result.find("3") != std::string::npos);
    EXPECT_TRUE(result.find("2") != std::string::npos);
}

TEST(ListFunctionsTestSuite, SortFunction) {
    std::string code = R"(
        numbers = [3, 1, 4, 2]
        sorted_numbers = sort(numbers)
        print(sorted_numbers[0])
        print(sorted_numbers[1])
        print(sorted_numbers[2])
        print(sorted_numbers[3])
        
        strings = ["c", "a", "b"]
        sorted_strings = sort(strings)
        print(sorted_strings[0])
        print(sorted_strings[1])
        print(sorted_strings[2])
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    
    std::string result = output.str();
    
    size_t pos1 = result.find("1");
    size_t pos2 = result.find("2", pos1);
    size_t pos3 = result.find("3", pos2);
    size_t pos4 = result.find("4", pos3);
    
    EXPECT_TRUE(pos1 != std::string::npos);
    EXPECT_TRUE(pos2 != std::string::npos);
    EXPECT_TRUE(pos3 != std::string::npos);
    EXPECT_TRUE(pos4 != std::string::npos);
    
    size_t posA = result.find("\"a\"");
    size_t posB = result.find("\"b\"", posA);
    size_t posC = result.find("\"c\"", posB);
    
    EXPECT_TRUE(posA != std::string::npos);
    EXPECT_TRUE(posB != std::string::npos);
    EXPECT_TRUE(posC != std::string::npos);
}
