#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(IntegrationTestSuite, FibonacciTest) {
    std::string code = R"(
        function fibonacci(n)
            if n == 0 then
                return 0
            else if n == 1 then
                return 1
            else
                return fibonacci(n - 1) + fibonacci(n - 2)
            end if
        end function
        
        for i in range(0, 10, 1)
            print(fibonacci(i))
        end for
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("0") != std::string::npos);
    EXPECT_TRUE(result.find("1") != std::string::npos);
    EXPECT_TRUE(result.find("2") != std::string::npos);
    EXPECT_TRUE(result.find("3") != std::string::npos);
    EXPECT_TRUE(result.find("5") != std::string::npos);
    EXPECT_TRUE(result.find("8") != std::string::npos);
    EXPECT_TRUE(result.find("13") != std::string::npos);
    EXPECT_TRUE(result.find("21") != std::string::npos);
    EXPECT_TRUE(result.find("34") != std::string::npos);
}

TEST(IntegrationTestSuite, BubbleSortTest) {
    std::string code = R"(
        function bubble_sort(arr)
            n = len(arr)
            for i in range(0, n, 1)
                for j in range(0, n-i-1, 1)
                    if arr[j] > arr[j+1] then
                        temp = arr[j]
                        arr[j] = arr[j+1]
                        arr[j+1] = temp
                    end if
                end for
            end for
            return arr
        end function
        
        list = [5, 3, 8, 4, 2]
        sorted = bubble_sort(list)
        for i in range(0, len(sorted), 1)
            print(sorted[i])
        end for
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    size_t pos2 = result.find("2");
    size_t pos3 = result.find("3", pos2);
    size_t pos4 = result.find("4", pos3);
    size_t pos5 = result.find("5", pos4);
    size_t pos8 = result.find("8", pos5);

    EXPECT_TRUE(pos2 != std::string::npos);
    EXPECT_TRUE(pos3 != std::string::npos);
    EXPECT_TRUE(pos4 != std::string::npos);
    EXPECT_TRUE(pos5 != std::string::npos);
    EXPECT_TRUE(pos8 != std::string::npos);
}

TEST(IntegrationTestSuite, StringProcessingTest) {
    std::string code = R"(
        function count_words(text)
            words = split(text, " ")
            return len(words)
        end function
        
        function longest_word(text)
            words = split(text, " ")
            max_len = 0
            longest = ""
            
            for i in range(0, len(words), 1)
                word = words[i]
                if len(word) > max_len then
                    max_len = len(word)
                    longest = word
                end if
            end for
            
            return longest
        end function
        
        text = "The quick brown fox jumps over the lazy dog"
        print("Word count: " + to_string(count_words(text)))
        print("Longest word: " + longest_word(text))
    )";

    std::istringstream input(code);
    std::ostringstream output;

    ASSERT_TRUE(interpret(input, output));
    std::string result = output.str();

    EXPECT_TRUE(result.find("Word count: 9") != std::string::npos);
    EXPECT_TRUE(result.find("Longest word: \"quick\"") != std::string::npos ||
                result.find("Longest word: \"jumps\"") != std::string::npos);
}
