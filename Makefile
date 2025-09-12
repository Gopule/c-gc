# Makefile for C Garbage Collector

# Compiler settings
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
TARGET = gc

# Source files
SOURCES = main.c vm.c object.c objnew.c stack.c bootlib.c munit/munit.c
OBJECTS = $(SOURCES:.c=.o)

# Header files (for dependencies)
HEADERS = vm.h object.h objnew.h stack.h bootlib.h munit/munit.h

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)

# Rebuild everything
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

# Install dependencies (placeholder - no external deps needed)
install-deps:
	@echo "No external dependencies required for this project"

# Help target
help:
	@echo "Available targets:"
	@echo "  all        - Build the garbage collector (default)"
	@echo "  clean      - Remove build artifacts"
	@echo "  rebuild    - Clean and rebuild"
	@echo "  run        - Build and run the program"
	@echo "  help       - Show this help message"

.PHONY: all clean rebuild run install-deps help
