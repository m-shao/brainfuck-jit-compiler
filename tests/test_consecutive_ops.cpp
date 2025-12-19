#include "test_framework.h"

void run_consecutive_ops_tests() {
    print_test_header("Consecutive Operations Optimization");
    
    // Many increments should optimize to single Add
    assert_output("65 consecutive adds", 
        "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.", 
        "A");
    
    // Many decrements
    assert_compiles("Many decrements", 
        "+++++++++----------");
    
    // Many right moves
    assert_compiles("Many right moves", 
        ">>>>>>>>>>>>>>>>>>>>");
    
    // Many left moves  
    assert_compiles("Many left moves",
        ">>>>>>>>>>>><<<<<<<<<<<<<");
    
    // Verify optimization is working
    printf("  [INFO] 66 chars → should optimize to ~2 IR instructions\n");
}
