#pragma once

#include <vector>

namespace calculator {
    class StackCalculator {
    public:
        // Used to push items onto the stack
        void push(double value);
        // Arithmetic operations
        double add();
        double subtract();
        double multiply();
        double divide();

        // Returns the size of the stack
        [[nodiscard]] std::size_t size() const noexcept;
    
    private:
        // Internal stack of the calculator
        std::vector<double> values_;
        
        // Used to pop the top valeue from the stack.
        double pop();
    };
}