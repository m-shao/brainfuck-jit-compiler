#include "test_framework.h"

const char* HELLO_WORLD = 
    "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>."
    ">---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.";

void run_hello_world_tests() {
    print_test_header("Hello World Program");
    
    // Print stats
    print_stats("Hello World", HELLO_WORLD);
    
    // Run the program
    run_program(HELLO_WORLD);
    
    printf("  ✓ Hello World executed successfully\n");
}
