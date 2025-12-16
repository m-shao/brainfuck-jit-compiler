CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall -Wextra
TARGET = brainfuck_jit_test

TEST_FILES = tests/test_basic_operations.cpp \
             tests/test_consecutive_ops.cpp \
             tests/test_mixed_operations.cpp \
             tests/test_clear_cell.cpp \
             tests/test_simple_loops.cpp \
             tests/test_nested_loops.cpp \
             tests/test_multiply.cpp \
             tests/test_hello_world.cpp \
             tests/test_edge_cases.cpp \
             tests/test_optimization_stats.cpp \
             tests/test_complex_programs.cpp

.PHONY: all clean run test help

all: $(TARGET)

$(TARGET): test_runner.cpp main.cpp tests/test_framework.h $(TEST_FILES) xbyak.h
	$(CXX) $(CXXFLAGS) -o $(TARGET) test_runner.cpp

run: $(TARGET)
	./$(TARGET)

test: run

clean:
	rm -f $(TARGET)

help:
	@echo "Brainfuck JIT Compiler - Build System"
	@echo ""
	@echo "Targets:"
	@echo "  make          - Build the test suite"
	@echo "  make run      - Build and run all tests"
	@echo "  make test     - Alias for 'make run'"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "Test Suites:"
	@echo "  - Basic Operations"
	@echo "  - Consecutive Operations"
	@echo "  - Mixed Operations"
	@echo "  - Clear Cell Patterns"
	@echo "  - Simple Loops"
	@echo "  - Nested Loops"
	@echo "  - Multiplication Patterns"
	@echo "  - Hello World"
	@echo "  - Edge Cases"
	@echo "  - Optimization Statistics"
	@echo "  - Complex Programs"
