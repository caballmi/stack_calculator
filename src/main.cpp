#include "calculator/stackCalculator.hpp"

#include <iostream>

int main() {
    calculator::StackCalculator calc;

    calc.push(10.0);
    calc.push(3.0);

    std::cout << "10 - 3 = " << calc.subtract() << std::endl;
}