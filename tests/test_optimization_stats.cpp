#include "test_framework.h"

void run_optimization_stats_tests() {
    print_test_header("Optimization Statistics");
    
    // Test that shows significant optimization
    const char* unoptimized = "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.";
    printf("\n  Test case: 65 '+' and 1 '.'\n");
    print_stats("Consecutive operations", unoptimized);
    printf("  Expected: ~2 IR instructions (Add + Output)\n");
    
    // Test mixed operations optimization
    const char* mixed = "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++-------.";
    printf("\n  Test case: 72 '+' and 7 '-'\n");
    print_stats("Mixed operations", mixed);
    printf("  Expected: ~2 IR instructions (net Add(65) + Output)\n");
    
    // Test clear cell optimization
    const char* clear = "++++++[-]+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.";
    printf("\n  Test case: Setup, clear, rebuild\n");
    print_stats("Clear cell pattern", clear);
    printf("  Expected: Add + Set(0) + Add + Output = 4 IR instructions\n");
}
