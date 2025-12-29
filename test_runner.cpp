#include <stdio.h>
#include "tests/test_framework.h"

// Forward declarations for all test suites
void run_basic_operations_tests();
void run_consecutive_ops_tests();
void run_mixed_operations_tests();
void run_clear_cell_tests();
void run_simple_loops_tests();
void run_nested_loops_tests();
void run_multiply_tests();
void run_hello_world_tests();
void run_edge_cases_tests();
void run_optimization_stats_tests();
void run_complex_programs_tests();

// Include all test files
#include "tests/test_basic_operations.cpp"
#include "tests/test_consecutive_ops.cpp"
#include "tests/test_mixed_operations.cpp"
#include "tests/test_clear_cell.cpp"
#include "tests/test_simple_loops.cpp"
#include "tests/test_nested_loops.cpp"
#include "tests/test_multiply.cpp"
#include "tests/test_hello_world.cpp"
#include "tests/test_edge_cases.cpp"
#include "tests/test_optimization_stats.cpp"
#include "tests/test_complex_programs.cpp"

int main() {
    printf("╔═══════════════════════════════════════╗\n");
    printf("║  Brainfuck JIT Compiler Test Suite   ║\n");
    printf("╚═══════════════════════════════════════╝\n");
    
    // Run all test suites
    run_basic_operations_tests();
    run_consecutive_ops_tests();
    run_mixed_operations_tests();
    run_clear_cell_tests();
    run_simple_loops_tests();
    run_nested_loops_tests();
    run_multiply_tests();
    run_hello_world_tests();
    run_edge_cases_tests();
    run_optimization_stats_tests();
    run_complex_programs_tests();
    
    // Print summary
    printf("\n╔═══════════════════════════════════════╗\n");
    printf("║            Test Summary               ║\n");
    printf("╠═══════════════════════════════════════╣\n");
    printf("║  Tests Passed: %-3d                   ║\n", get_tests_passed());
    printf("║  Tests Failed: %-3d                   ║\n", get_tests_failed());
    printf("╚═══════════════════════════════════════╝\n");
    
    return get_tests_failed() > 0 ? 1 : 0;
}
