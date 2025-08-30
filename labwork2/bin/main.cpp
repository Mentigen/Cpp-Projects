#include "number.h"
#include <iostream>
#include <climits>

int main() {

    const char* str = "1";
    // unsigned int shift2 =  0;
    uint239_t num2 = FromString(str, 0);
    //std::cout << "Srtg: " << num2 << std::endl;

    //uint239_t num0 = FromInt(INT_MAX, 246);
    uint239_t num1 = FromInt(1, 0);
    uint239_t sum = num1 + num2;
    uint239_t diff = num1 - num2;

    std::cout << "Num1: " << num1 << std::endl;
    std::cout << "Num2: " << num2 << std::endl;
    // std::cout << "Summ: " << sum << std::endl;
    // std::cout << "Diff: " << diff << std::endl;

    // uint239_t product = num1 * num2;
    // std::cout << "Prod: " << product << std::endl;

    uint239_t quotient = num1 / num2;
    std::cout << "Quot: " << quotient << std::endl;

    // if (num1 == num2) {
    //      std::cout << "num1 == num2" << std::endl;
    // } else {
    //     std::cout << "num1 != num2" << std::endl;
    // }

    return 0;
}