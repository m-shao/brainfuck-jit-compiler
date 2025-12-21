#include "test_framework.h"

void run_nested_loops_tests() {
    print_test_header("Nested Loops");
    
    // Simple nested loops
    assert_output("2-level nested loop",
        "+++[>+++++<-]>[<+>-]++++++++++.",
        "P");
    
    // Deeper nesting
    assert_compiles("3-level nested loops",
        "+++[>++[>++<-]<-]");
    
    // Complex nesting with multiple cells
    assert_compiles("Complex nested structure",
        "++++[>+++[>++<-]>+<-]");
    
    // Multiple nested loops in sequence
    assert_compiles("Sequential nested loops",
        "++[>++[>++<-]<-]>>[-]<<++[>++[>++<-]<-]");
    
    printf("  [INFO] Testing proper label management for nested loops\n");
}
