#include "test_framework.h"

void run_simple_loops_tests() {
    print_test_header("Simple Loops");
    
    // Basic loop
    assert_output("Simple countdown loop",
        "+++++[>+<-]>.",
        "\x05");  // ASCII 5
    
    // Loop that modifies multiple cells
    assert_output("Loop with multiple operations",
        "++++++++++[>++++++<-]>+++++.",
        "A");
    
    // Empty loop (cell is 0, should skip)
    assert_compiles("Skip loop when cell is 0",
        "[++++++]");
    
    // Loop that runs once
    assert_compiles("Loop runs once",
        "+[>+<-]");
    
    // Nested basic loop
    assert_compiles("Two loops in sequence",
        "+++[>++<-]>[-]");
}
