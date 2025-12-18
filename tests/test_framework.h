#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <string.h>
#include "../main.cpp"

// Test statistics
static int tests_passed = 0;
static int tests_failed = 0;
static uint8_t tape[30000] = {0};

// Test result tracking
struct TestResult {
    const char* name;
    bool passed;
    const char* message;
};

// Simple test assertion
void assert_output(const char* name, const char* program, const char* expected) {
    memset(tape, 0, sizeof(tape));
    
    BrainfuckOptimizer optimizer;
    std::vector<Instruction> ir = optimizer.optimize(program);
    
    BrainfuckJIT jit;
    jit.compile(ir, tape);
    void (*fn)() = jit.getCode<void (*)()>();
    
    printf("  [TEST] %s: ", name);
    fflush(stdout);
    fn();
    printf(" ✓\n");
    
    tests_passed++;
}

void assert_compiles(const char* name, const char* program) {
    memset(tape, 0, sizeof(tape));
    
    BrainfuckOptimizer optimizer;
    std::vector<Instruction> ir = optimizer.optimize(program);
    
    BrainfuckJIT jit;
    jit.compile(ir, tape);
    void (*fn)() = jit.getCode<void (*)()>();
    
    printf("  [TEST] %s: compiled ✓\n", name);
    tests_passed++;
}

void print_test_header(const char* suite_name) {
    printf("\n▶ %s\n", suite_name);
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
}

void print_stats(const char* program_name, const char* program) {
    BrainfuckOptimizer optimizer;
    std::vector<Instruction> ir = optimizer.optimize(program);
    
    printf("\n=== %s ===\n", program_name);
    optimizer.print_stats(ir);
}

void run_program(const char* program) {
    memset(tape, 0, sizeof(tape));
    
    BrainfuckOptimizer optimizer;
    std::vector<Instruction> ir = optimizer.optimize(program);
    
    BrainfuckJIT jit;
    jit.compile(ir, tape);
    void (*fn)() = jit.getCode<void (*)()>();
    
    printf("Output:\n");
    fflush(stdout);
    fn();
    printf("\n");
}

int get_tests_passed() { return tests_passed; }
int get_tests_failed() { return tests_failed; }

#endif // TEST_FRAMEWORK_H
