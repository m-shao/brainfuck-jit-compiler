#include "test_framework.h"

void run_mixed_operations_tests() {
    print_test_header("Mixed Operations Optimization");
    
    // Plus and minus mixed (net result)
    assert_output("Mixed +/- (net positive)", 
        "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++-------.", 
        "A");
    
    // More complex mixing
    assert_output("Complex mixing", 
        "++++++++--++++++++--++++++++--++++++++--++++++++--++++++++--++++++++--++++++++--++++++++--.", 
        "A");
    
    // Left and right mixed (net result)
    assert_compiles("Mixed >/< (net right)",
        ">>>>>>>><<<<>>>>>>>><<<<>>>>>>>><<<<>>>>>>>><<<<");
    
    // Should cancel out to zero movement
    assert_compiles("Canceling movements",
        ">>><<<>>><<<>>><<<");
    
    printf("  [INFO] These should optimize to net result operations\n");
}
