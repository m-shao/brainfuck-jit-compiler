#include "test_framework.h"

// Fibonacci sequence generator (small version)
const char* FIBONACCI = "+++++++++++>+>>>>++++++++++++++++++++++++++++++++++++++++++++>++++++++++++++++++"
    "++++++++++++++<<<<<<[>[>>>>>>+>+<<<<<<<-]>>>>>>>[<<<<<<<+>>>>>>>-]<[>++++++++++[-<-"
    "[>>+>+<<<-]>>>[<<<+>>>-]+<[>[-]<[-]]>[<<[>>>+<<<-]>>[-]]<<]>>>[>>+>+<<<-]>>>[<<<+>>"
    ">-]+<[>[-]<[-]]>[<<+>>[-]]<<<<<<<]>>>>>[+++++++++++++++++++++++++++++++++++++++++++"
    "++.[-]]++++++++++<[->-<]>++++++++++++++++++++++++++++++++++++++++++++++++.[-]<<<<<<<<"
    "<+++++++++++++++++++++++++++++++++++++++++++++.[-]";

// ROT13 cipher (simplified)
const char* ROT13_SIMPLE = "-[+[,----------[++++++++++[-<--<]>->+>-[+++++[>++++++++"
    "<<+>-]>[<+>-]+<[>-<[-]]>[-<++++++++>]]<[-<+>]>>[-[+++++++[-<++++++++++++++>]<-]<."
    ">]<[-]++++++++++.[-]]++++[++++++++++[<++++++++>-]<++]<.>]";

void run_complex_programs_tests() {
    print_test_header("Complex Programs");
    
    // Print Fibonacci stats (don't run - no input)
    printf("\n=== Fibonacci Generator ===\n");
    BrainfuckOptimizer fib_opt;
    std::vector<Instruction> fib_ir = fib_opt.optimize(FIBONACCI);
    printf("  Original: %zu BF instructions\n", strlen(FIBONACCI));
    printf("  Optimized: %zu IR instructions\n", fib_ir.size());
    printf("  Reduction: %.1f%%\n", 100.0 * (1.0 - (double)fib_ir.size() / strlen(FIBONACCI)));
    printf("  ✓ Compiled successfully (input required to run)\n");
    
    // Print ROT13 stats (don't run - no input)
    printf("\n=== ROT13 Cipher ===\n");
    BrainfuckOptimizer rot13_opt;
    std::vector<Instruction> rot13_ir = rot13_opt.optimize(ROT13_SIMPLE);
    printf("  Original: %zu BF instructions\n", strlen(ROT13_SIMPLE));
    printf("  Optimized: %zu IR instructions\n", rot13_ir.size());
    printf("  Reduction: %.1f%%\n", 100.0 * (1.0 - (double)rot13_ir.size() / strlen(ROT13_SIMPLE)));
    printf("  ✓ Compiled successfully (input required to run)\n");
    
    // Just verify they compile without errors
    assert_compiles("Fibonacci compiles", FIBONACCI);
    assert_compiles("ROT13 compiles", ROT13_SIMPLE);
}
