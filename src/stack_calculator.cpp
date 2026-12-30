#include "calculator/stackCalculator.hpp"

#include <stdexcept>

namespace calculator {

void StackCalculator::push(double value) {
    values_.push_back(value);
}

double StackCalculator::pop() {
    if (values_.empty()) {
        throw std::underflow_error("Not enough values on the stack");
    }

    const double value = values_.back();
    values_.pop_back();
    return value;
}

double StackCalculator::add() {
    const double right = pop();
    const double left = pop();
    const double result = left + right;
    push(result);
    return result;
}

double StackCalculator::subtract() {
    const double right = pop();
    const double left = pop();
    const double result = left - right;
    push(result);
    return result;
}

double StackCalculator::multiply() {
    const double right = pop();
    const double left = pop();
    const double result = left * right;
    push(result);
    return result;
}

double StackCalculator::divide() {
    const double right = pop();

    if (right == 0.0) {
        push(right);
        throw std::domain_error("Division by zero");
    }

    const double left = pop();
    const double result = left / right;
    push(result);
    return result;
}

std::size_t StackCalculator::size() const noexcept {
    return values_.size();
}

}