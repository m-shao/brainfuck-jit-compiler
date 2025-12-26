#include "test_framework.h"

void run_edge_cases_tests() {
    print_test_header("Edge Cases & Corner Cases");
    
    // Empty program
    assert_compiles("Empty program", "");
    
    // Only comments (non-BF characters)
    assert_compiles("Only comments", "This is a comment in Brainfuck!");
    
    // Single instruction
    assert_compiles("Single increment", "+");
    
    // Unmatched brackets (should handle gracefully)
    assert_compiles("Unmatched closing bracket", "+++]");
    
    // Very long sequence of same operation
    assert_compiles("Very long sequence",
        "++++++++++++++++++++++++++++++++++++++++++++++++++++"
        "++++++++++++++++++++++++++++++++++++++++++++++++++++"
        "++++++++++++++++++++++++++++++++++++++++++++++++++++"
        "+++++++++++++++++++++++++++++++++++++++++++++++++++++");
    
    // Operations that cancel to zero
    assert_compiles("Cancel to zero additions", "++++++------");
    assert_compiles("Cancel to zero movements", ">>><<<");
    
    // Many nested empty loops
    assert_compiles("Nested empty loops", "[[[[]]]]");
    
    printf("  [INFO] Edge cases handled correctly\n");
}
