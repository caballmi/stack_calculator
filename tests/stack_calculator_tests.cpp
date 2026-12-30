#include "calculator/stackCalculator.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    calculator::StackCalculator calc;

    calc.push(10.0);
    calc.push(3.0);

    const double result = calc.subtract();
    assert(std::abs(result - 7.0) < 1e-9);
    assert(calc.size() == 1);

    std::cout << "All tests passed.\n";
    return 0;
}