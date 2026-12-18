# Define compiler and compiler flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c23 -g -Iinclude

# Target for final executable
TARGET = calculator
# Targets for testing
TEST_STACK = build/test_stack
TEST_CALCULATOR = build/test_calculator
TEST_UTILS = build/test_utils
TEST_MAIN = build/test_main

# Define the application modules aside from main.c
APP_SRCS = src/stack.c src/calculator.c src/app.c src/utils.c
# Define matching object files
APP_OBJS = $(patsubst src/%.c,build/obj/%.o,$(APP_SRCS))
# Define object file for main.c
MAIN_OBJ = build/obj/main.o

# Mark action names
.PHONY: all test clean

# Running make builds the target
all: $(TARGET)

# Define target dependencies (object files)
$(TARGET): $(APP_OBJS) $(MAIN_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compiles a source file into its production object file
# Example: src/stack.c -> build/obj/stack.o
build/obj/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Compiles test source files into test object files
# Example: tests/test_stack.c -> build/test-obj/test_stack.o
build/test-obj/%.o: tests/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Link the stack test runner with the stack implementation to create
# build/test_stack
$(TEST_STACK): build/test-obj/test_stack.o build/test-obj/stack.o
	$(CC) $(CFLAGS) -o $@ $^

build/test-obj/stack.o: src/stack.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@


# Link the stack utils runner with the utils implementation to create
# build/test_utils
$(TEST_UTILS): build/test-obj/test_utils.o \
			   build/test-obj/utils.o \
			   build/test-obj/stack.o
	$(CC) $(CFLAGS) -o $@ $^

build/test-obj/utils.o: src/utils.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@


# Link the calculator test runner with the calculator
# and stack implementations
$(TEST_CALCULATOR): build/test-obj/test_calculator.o \
                    build/test-obj/calculator.o \
                    build/test-obj/stack.o
	$(CC) $(CFLAGS) -o $@ $^

build/test-obj/calculator.o: src/calculator.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@


# Link the main/application test runner with the application and
# modules it needs. This assumes src/app.c exists and contains the
# application logic separate from src/main.c
$(TEST_MAIN): build/test-obj/test_main.o \
              build/test-obj/app.o \
              build/test-obj/calculator.o \
              build/test-obj/stack.o \
			  build/test-obj/utils.o
	$(CC) $(CFLAGS) -o $@ $^

build/test-obj/app.o: src/app.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Builds all three test executables, the nruns each one.
# If a test program exits witha failure status, make stops and
# reports that the test target failed.
test: $(TEST_STACK) $(TEST_CALCULATOR) $(TEST_MAIN) $(TEST_UTILS)
	./$(TEST_STACK)
	./$(TEST_CALCULATOR)
	./$(TEST_UTILS)
	./$(TEST_MAIN)


# Removes the genrated build directory and the calculator executable.
# Since build contains generated files, its fine to remove it.
clean:
	rm -rf build $(TARGET)
