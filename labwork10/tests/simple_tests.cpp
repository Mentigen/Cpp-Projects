#include <gtest/gtest.h>
#include <lib/interpreter.h>

#include <sstream>

TEST(SimpleArithmeticTests, Addition) {
    std::string code = "print(5 + 3)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "8");
}

TEST(SimpleArithmeticTests, Subtraction) {
    std::string code = "print(10 - 4)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "6");
}

TEST(SimpleArithmeticTests, Multiplication) {
    std::string code = "print(3 * 7)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "21");
}

TEST(SimpleArithmeticTests, Division) {
    std::string code = "print(20 / 5)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "4");
}

TEST(SimpleStringTests, StringConcatenation) {
    std::string code = "print(\"Hello\" + \" \" + \"World\")";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "\"Hello World\"");
}

TEST(SimpleStringTests, StringRepetition) {
    std::string code = "print(\"a\" * 3)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "\"aaa\"");
}

TEST(SimpleComparisonTests, EqualTest) {
    std::string code = "print(5 == 5)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "true");
}

TEST(SimpleComparisonTests, NotEqualTest) {
    std::string code = "print(5 != 10)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "true");
}

TEST(SimpleComparisonTests, GreaterThanTest) {
    std::string code = "print(10 > 5)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "true");
}

TEST(SimpleComparisonTests, LessThanTest) {
    std::string code = "print(3 < 7)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "true");
}

TEST(SimpleVariableTests, Assignment) {
    std::string code = "x = 42\nprint(x)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "42");
}

TEST(SimpleVariableTests, Reassignment) {
    std::string code = "x = 10\nx = 20\nprint(x)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "20");
}

TEST(SimpleVariableTests, CompoundAssignment) {
    std::string code = "x = 5\nx += 3\nprint(x)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "8");
}

TEST(SimpleListTests, ListIndexing) {
    std::string code = "list = [10, 20, 30]\nprint(list[1])";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "20");
}

TEST(SimpleIfTests, IfTrueTest) {
    std::string code = "if true then\n  print(\"yes\")\nend if";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "\"yes\"");
}

TEST(SimpleIfTests, IfFalseTest) {
    std::string code =
        "if false then\n  print(\"yes\")\nelse\n  print(\"no\")\nend if";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "\"no\"");
}

TEST(SimpleLoopTests, ForLoopTest) {
    std::string code =
        "sum = 0\nfor i in range(1, 4, 1)\n  sum = sum + i\nend "
        "for\nprint(sum)";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "6");
}

TEST(SimpleFunctionTests, FunctionDeclarationAndCall) {
    std::string code =
        "function add(a, b)\n  return a + b\nend function\nprint(add(3, 4))";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "7");
}

TEST(SimpleFunctionTests, FunctionWithNoParameters) {
    std::string code =
        "function get_five()\n  return 5\nend function\nprint(get_five())";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "5");
}

TEST(SimpleFunctionTests, FunctionWithNoReturn) {
    std::string code =
        "function print_hello()\n  print(\"hello\")\nend "
        "function\nprint_hello()";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "\"hello\"");
}

TEST(SimpleBuiltinTests, LenFunction) {
    std::string code = "print(len([1, 2, 3, 4]))";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "4");
}

TEST(SimpleBuiltinTests, AbsFunction) {
    std::string code = "print(abs(-5))";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "5");
}

TEST(SimpleBuiltinTests, SqrtFunction) {
    std::string code = "print(sqrt(4))";
    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "2");
}