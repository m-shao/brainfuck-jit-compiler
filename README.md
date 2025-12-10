# Brainfuck JIT Compiler

A high-performance JIT (Just-In-Time) compiler for Brainfuck written in C++ using the Xbyak assembler library.

## Features

- **3-Stage Architecture**: Parse → IR → x86-64 machine code
- **Peephole Optimizations**: Consecutive operations, clear cell patterns
- **Pure Assembly Output**: Uses Linux syscalls (no libc dependencies)
- **Fast Execution**: Compiles to native x86-64 code

## Architecture

```
Brainfuck Source → IR Optimizer → JIT Compiler → x86-64 Machine Code
     (text)            (IR)         (assembly)      (executable)
```

### Optimizations

1. **Consecutive Operations** - `++++` → `Add(4)`
2. **Mixed Direction** - `+++++---` → `Add(2)`
3. **Clear Cell Pattern** - `[-]` → `Set(0)`
4. **Efficient Codegen** - Smart instruction selection (inc vs add)

## Files

- `main.cpp` - Core compiler implementation (optimizer + JIT)
- `test_runner.cpp` - Main test runner
- `tests/` - Modular test suite (11 test suites, 40+ tests)
  - `test_framework.h` - Testing utilities
  - `test_basic_operations.cpp` - Basic BF operations
  - `test_consecutive_ops.cpp` - Consecutive operation optimization
  - `test_mixed_operations.cpp` - Mixed operation optimization
  - `test_clear_cell.cpp` - Clear cell pattern tests
  - `test_simple_loops.cpp` - Basic loop tests
  - `test_nested_loops.cpp` - Nested loop tests
  - `test_multiply.cpp` - Multiplication patterns
  - `test_hello_world.cpp` - Hello World program
  - `test_edge_cases.cpp` - Edge cases & corner cases
  - `test_optimization_stats.cpp` - Optimization statistics
  - `test_complex_programs.cpp` - Complex programs (Fibonacci, ROT13)
- `xbyak.h` - Xbyak assembler library (header-only)
- `Makefile` - Build system

## Building & Running

### On Linux/WSL

```bash
# Build
make

# Run tests
make run

# Clean
make clean
```

### Manual Compilation

```bash
g++ -std=c++11 -O2 -o brainfuck_jit_test test.cpp
./brainfuck_jit_test
```

## Test Suite

The test suite includes **11 test suites** with **40+ individual tests**:

### Test Suites:
1. **Basic Operations** - Simple BF operations (+, -, >, <, ., ,)
2. **Consecutive Operations** - Optimization of repeated operations
3. **Mixed Operations** - Net result optimization (e.g., ++++---)
4. **Clear Cell Patterns** - [-] and [+] pattern recognition
5. **Simple Loops** - Basic loop functionality
6. **Nested Loops** - Multi-level nested loop handling
7. **Multiplication Patterns** - Common multiplication idioms
8. **Hello World** - Classic Hello World program
9. **Edge Cases** - Empty programs, comments, unmatched brackets
10. **Optimization Statistics** - Verification of optimization ratios
11. **Complex Programs** - Fibonacci, ROT13 cipher

All tests are modular and located in the `tests/` directory.

## Performance

On the "Hello World" program:
- Original: 102 Brainfuck instructions
- Optimized: 56 IR instructions
- **Reduction: 45.1%**

## Technical Details

### IR Instructions

```cpp
enum class OpCode {
    Move,       // Move data pointer by offset
    Add,        // Add to current cell
    Set,        // Set current cell to value
    Output,     // Write current cell to stdout
    Input,      // Read from stdin to current cell
    LoopStart,  // Start of while loop
    LoopEnd     // End of while loop
};
```

### Generated Assembly

Uses Linux syscalls for I/O:
- **Output**: `syscall(1, stdout, buffer, 1)` - write
- **Input**: `syscall(0, stdin, buffer, 1)` - read

### Calling Convention

- **Data pointer**: `rbx` (callee-saved)
- **Tape**: 30,000 bytes static array
- **Prologue**: Save rbx, load tape address
- **Epilogue**: Restore rbx, return

## Examples

### Simple Program

```brainfuck
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.
```
Output: `A` (ASCII 65)

### Optimized:
```
Add(65)
Output
```

### Loop Example

```brainfuck
++++++++++[>++++++<-]>+++++.
```
Output: `A` (10 × 6 + 5 = 65)

## License

Educational project - feel free to use and modify!

## Credits

- **Xbyak** - JIT assembler library by MITSUNARI Shigeo
- **Mandelbrot** - Brainfuck implementation by Erik Bosman
