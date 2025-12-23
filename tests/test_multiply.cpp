#include "test_framework.h"

void run_multiply_tests() {
    print_test_header("Multiplication Patterns");
    
    // Basic multiply: 10 * 6 = 60
    assert_output("Multiply 10 * 6",
        "++++++++++[>++++++<-]>.",
        "<");  // ASCII 60
    
    // Add after multiply: 10 * 6 + 5 = 65
    assert_output("Multiply then add",
        "++++++++++[>++++++<-]>+++++.",
        "A");
    
    // Larger multiplication
    assert_output("Larger multiply 13 * 5",
        "+++++++++++++[>+++++<-]>.",
        "A");
    
    // Double multiplication in sequence
    assert_compiles("Two multiplications",
        "+++++[>+++<-]>[>++++<-]");
    
    printf("  [INFO] Multiplication is a common Brainfuck pattern\n");
}
