# Stack Calculator

A C++23 command-line calculator that evaluates arithmetic expressions in 
infix, prefix and postfix notation. The project is organized as a reusable calculator
library with a separate command-line application and CTest-based tests.

## Features

- Evaluates prefix and postfix arithmetic expressions
- Supports addition, subtraction, multiplication, and division.
- Uses a stack-based evaluation model for:
  - Evaluating expressions
  - Validating postfix and prefix expressions
- Handles invalid input and arithmetic errors with exceptions
- Builds with CMake and runs tests through CTest

## Example
```text
$./build/stack_calculator
Welcome to stack calculator
Postfix: 10 3 -
Prefix: - 10 3
Infix: 10 - 3
Commands: help, quit
> 10 3 -
= 7
> - 10 3
= 7
> 10 - 3
= 7
> quit
Goodbye.
```
```
```

Expressions are entered on one line, and evaluated by the calculator to determine their 
validity before calculating the result.

# Requirements

- CMake  3.20 or calculator
- A C++23 compiler, such as Apple Clang, Clang, GCC or MSVC
- VS Code with the C/C++ and CMake Tools extensions (optional)
  - The repository contains files used by VS Code to handle building with CMake

# Build

From the repository root:

```bash
cmake --preset default
cmake --build --preset default
```

Run the application

```bash
./build/stack_calculator
```

## Run tests

```bash
ctest --preset default
```

The test output is shown when a test fails.

## Project layout

```text
.
├── cmake_install.cmake
├── CMakeCache.txt
├── CMakeLists.txt
├── CMakePresets.json
├── include
│   └── calculator
│       └── stackCalculator.hpp
├── README.md
├── src
│   ├── main.cpp
│   └── stack_calculator.cpp
└── tests
    └── stack_calculator_tests.cpp
```

- `include/` contains the calculator's public interface.
- `src/` contains the calculator's implementation and command-line application.
- `tests/` contains automated tests.
- `CMakeLists.txt` defines the library, executable, and tests.
- `CMakePresets.json` provides a repeatable CMake configuration.


## Design

## Future improvements

- Expand test coverage for malformed expressions and arithmetic edge cases
- Add more operations, such as exponentiation
- Create a GUI interface
- Add continuous integration for automated builds and tests

To be determined.
