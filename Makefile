# Define the compiler
CC = gcc

# Define the flags for compilation
# -Wall/-Wextra: enable useful warnings
# -std=c23: selects the C23 standard
#  -g: adds debugging info for GDB
#  -Iinclude: tells the compiler to look in 'include/' for header files
CFLAGS = -Wall -Wextra -std=c23 -g -Iinclude

# Name the final executable
TARGET = calculator

# List the source files used in the project
SRCS = src/main.c src/stack.c src/calculator.c

# Create a list of object files from the list of source files
OBJS = $(SRCS:.c=.o)

# Mark `all` and `clean` as action names rather than files
.PHONY: all clean

# Make `all` the default build target. Running `make` builds the executable.
all: $(TARGET)

# The executable depends on the object files. Compilation happens
# with the following expansions:
# 	$(CC) expands to gcc
# 	$(CFLAGS) expands to the compiler options
# 	-o $@ expands to name the output using the current target 'calculator'
# 	$^ expands to all prerequisites, i.e the object files
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Pattern rule: any object ending in '.o' can be built from source file
# with the same base name ending in '.c'.
# 	$< expands to the first prerequisite, the '.c' file
# 	$@ expands to the target, the '.o' file
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@
	
# Declare target named clean. Deletes the object files and executable
clean:
	rm -rf $(OBJS) $(TARGET)
