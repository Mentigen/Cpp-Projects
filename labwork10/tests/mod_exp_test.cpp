#include <gtest/gtest.h>
#include <sstream>
#include "../lib/interpreter.h"

TEST(ModuloExponentTests, ModuloOperator) {
    std::stringstream input("print(10 % 3);"); 
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(output.str(), "1");
}

TEST(ModuloExponentTests, ModuloNegativeNumbers) {
    std::stringstream input("print(-10 % 3);"); 
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(output.str(), "-1");
}

TEST(ModuloExponentTests, ModuloFloats) {
    std::stringstream input("print(10.5 % 3.2);");
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_NEAR(std::stod(output.str()), 0.9, 0.00001);
}

TEST(ModuloExponentTests, ModuloByZero) {
    std::stringstream input("print(10 % 0);");
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_FALSE(success);
}

TEST(ModuloExponentTests, ExponentOperator) {
    std::stringstream input("print(2 ^ 3);");
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(output.str(), "8");
}

TEST(ModuloExponentTests, ExponentWithNegativeBase) {
    std::stringstream input("print((-2) ^ 3);");
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(output.str(), "-8");
}

TEST(ModuloExponentTests, ExponentWithFractionalPower) {
    std::stringstream input("print(9 ^ 0.5);");
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_NEAR(std::stod(output.str()), 3.0, 0.00001);
}

TEST(ModuloExponentTests, CompoundModuloAssignment) {
    std::stringstream input("a = 10; a %= 3; print(a);");
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(output.str(), "1");
}

TEST(ModuloExponentTests, CompoundExponentAssignment) {
    std::stringstream input("a = 2; a ^= 3; print(a);"); 
    std::stringstream output;
    
    bool success = interpret(input, output);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(output.str(), "8");
}
