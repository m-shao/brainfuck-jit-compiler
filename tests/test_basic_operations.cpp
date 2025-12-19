#include "test_framework.h"

void run_basic_operations_tests() {
    print_test_header("Basic Operations");
    
    // Simple output
    assert_output("Single character output", 
        "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.", 
        "A");
    
    // Multiple operations
    assert_output("Multiple adds", 
        "++++++++++.", 
        "\\n");
    
    // Pointer movement
    assert_compiles("Pointer movement right", ">>>>>>>>>>>>");
    
    // Pointer movement left  
    assert_compiles("Pointer movement left", "<<<<<<<<<<");
    
    // Mixed pointer movement
    assert_compiles("Mixed pointer movement", ">>><<<>><<");
}
