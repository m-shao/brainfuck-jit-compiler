#include "test_framework.h"

void run_clear_cell_tests() {
    print_test_header("Clear Cell Pattern Optimization");
    
    // [-] pattern should become Set(0)
    assert_output("Clear cell with [-]", 
        "++++++[-]+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.", 
        "H");
    
    // [+] pattern should also become Set(0)
    assert_output("Clear cell with [+]",
        "++++++[+]+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.",
        "H");
    
    // Multiple clear patterns
    assert_compiles("Multiple clears",
        "+++++[-]+++++[-]+++++[-]");
    
    // Clear in sequence
    assert_output("Clear then rebuild",
        "+++++++++[-]+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++.",
        "H");
    
    printf("  [INFO] [-] and [+] should optimize to Set(0)\n");
}
