cmake_minimum_required(VERSION 3.20)

project(stack_calculator
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(calculator
    src/stack_calculator.cpp
)

target_include_directories(calculator
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(stack_calculator
    src/main.cpp
)

target_link_libraries(stack_calculator
    PRIVATE
        calculator
)

if(BUILD_TESTING)
    add_executable(calculator_tests
        tests/stack_calculator_tests.cpp
    )

    target_link_libraries(calculator_tests
        PRIVATE 
            calculator
    )

    add_test(
        NAME calculator_tests
        COMMAND calculator_tests
    )
endif()