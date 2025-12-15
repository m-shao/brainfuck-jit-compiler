#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <vector>

#include "xbyak.h"

// ============== IR (Intermediate Representation) ==============

enum class OpCode {
    Move,       // Move pointer by offset
    Add,        // Add to current cell
    Set,        // Set current cell to value
    Output,     // Print current cell
    Input,      // Read into current cell
    LoopStart,  // Start of loop
    LoopEnd     // End of loop
};

struct Instruction {
    OpCode op;
    int arg;  // Offset for Move, amount for Add, value for Set, loop_id for loops
    
    Instruction(OpCode op, int arg = 0) : op(op), arg(arg) {}
};

// ============== IR Optimizer ==============

class BrainfuckOptimizer {
public:
    std::vector<Instruction> optimize(const char* program) {
        std::vector<Instruction> ir; // IR (Intermidate Representation)
        original_length = strlen(program);
        
        for (size_t i = 0; program[i]; i++) {
            switch (program[i]) {
                case '>':
                case '<': {
                    // Optimize consecutive pointer moves (any mix of > and <)
                    int offset = (program[i] == '>') ? 1 : -1;
                    while (program[i + 1] == '>' || program[i + 1] == '<') {
                        i++;
                        offset += (program[i] == '>') ? 1 : -1;
                    }
                    // Only emit if net movement is non-zero
                    if (offset != 0) {
                        ir.push_back(Instruction(OpCode::Move, offset));
                    }
                    break;
                }
                
                case '+':
                case '-': {
                    // Optimize consecutive adds (any mix of + and -)
                    int amount = (program[i] == '+') ? 1 : -1;
                    while (program[i + 1] == '+' || program[i + 1] == '-') {
                        i++;
                        amount += (program[i] == '+') ? 1 : -1;
                    }
                    // Only emit if net change is non-zero
                    if (amount != 0) {
                        ir.push_back(Instruction(OpCode::Add, amount));
                    }
                    break;
                }
                
                case '.':
                    ir.push_back(Instruction(OpCode::Output));
                    break;
                    
                case ',':
                    ir.push_back(Instruction(OpCode::Input));
                    break;
                    
                case '[': {
                    // Check for common patterns
                    if (program[i + 1] == '-' && program[i + 2] == ']') {
                        // [-] pattern: set to zero
                        ir.push_back(Instruction(OpCode::Set, 0));
                        i += 2;
                    } else if (program[i + 1] == '+' && program[i + 2] == ']') {
                        // [+] pattern: also set to zero (overflows at 255 -> 0)
                        ir.push_back(Instruction(OpCode::Set, 0));
                        i += 2;
                    } else {
                        // Regular loop
                        int loop_id = next_loop_id++;
                        ir.push_back(Instruction(OpCode::LoopStart, loop_id));
                        loop_stack.push_back(loop_id);
                    }
                    break;
                }
                
                case ']': {
                    if (!loop_stack.empty()) {
                        int loop_id = loop_stack.back();
                        loop_stack.pop_back();
                        ir.push_back(Instruction(OpCode::LoopEnd, loop_id));
                    }
                    break;
                }
            }
        }
        
        return ir;
    }
    
    void print_stats(const std::vector<Instruction>& ir) {
        printf("Optimization Stats:\n");
        printf("  Original BF instructions: %zu\n", original_length);
        printf("  Optimized IR instructions: %zu\n", ir.size());
        printf("  Reduction: %.1f%%\n\n", 
               100.0 * (1.0 - (double)ir.size() / original_length));
        
        // Count instruction types
        int moves = 0, adds = 0, sets = 0, ios = 0, loops = 0;
        for (const Instruction& inst : ir) {
            switch (inst.op) {
                case OpCode::Move: moves++; break;
                case OpCode::Add: adds++; break;
                case OpCode::Set: sets++; break;
                case OpCode::Output:
                case OpCode::Input: ios++; break;
                case OpCode::LoopStart:
                case OpCode::LoopEnd: loops++; break;
            }
        }
        
        printf("  IR Breakdown:\n");
        if (moves) printf("    Move: %d\n", moves);
        if (adds) printf("    Add:  %d\n", adds);
        if (sets) printf("    Set:  %d\n", sets);
        if (ios) printf("    I/O:  %d\n", ios);
        if (loops) printf("    Loop: %d\n", loops);
        printf("\n");
    }
    
private:
    size_t original_length = 0;
    int next_loop_id = 0;
    std::vector<int> loop_stack;
};

// ============== JIT Compiler ==============

class BrainfuckJIT : public Xbyak::CodeGenerator {
public:
    BrainfuckJIT() : Xbyak::CodeGenerator(16 * 1024 * 1024) {
        // Enable automatic near jump for labels that are too far
        setDefaultJmpNEAR(true);
    }
    
    void compile(const std::vector<Instruction>& ir, uint8_t* tape) {
        // Map to store loop labels
        std::vector<Xbyak::Label> loop_starts;
        std::vector<Xbyak::Label> loop_ends;
        
        // Pre-allocate labels for all loops
        int max_loop_id = 0;
        for (const Instruction& inst : ir) {
            if (inst.op == OpCode::LoopStart || inst.op == OpCode::LoopEnd) {
                if (inst.arg > max_loop_id) max_loop_id = inst.arg;
            }
        }
        loop_starts.resize(max_loop_id + 1);
        loop_ends.resize(max_loop_id + 1);
        
        // -------- PROLOGUE --------
        push(rbx);  // Save rbx (callee-saved)
        
        // Load tape address into rbx (our data pointer)
        mov(rbx, (size_t)tape);
        
        // -------- COMPILE IR INSTRUCTIONS --------
        for (const Instruction& inst : ir) {
            switch (inst.op) {
                case OpCode::Move:
                    // Move pointer by offset
                    if (inst.arg == 1) {
                        inc(rbx);
                    } else if (inst.arg == -1) {
                        dec(rbx);
                    } else if (inst.arg > 0) {
                        add(rbx, inst.arg);
                    } else if (inst.arg < 0) {
                        sub(rbx, -inst.arg);
                    }
                    break;
                    
                case OpCode::Add:
                    // Add to current cell
                    if (inst.arg == 1) {
                        inc(byte [rbx]);
                    } else if (inst.arg == -1) {
                        dec(byte [rbx]);
                    } else if (inst.arg > 0 && inst.arg <= 127) {
                        add(byte [rbx], inst.arg);
                    } else if (inst.arg < 0 && inst.arg >= -128) {
                        sub(byte [rbx], -inst.arg);
                    } else {
                        // For larger values, use register
                        mov(al, inst.arg & 0xFF);
                        add(byte [rbx], al);
                    }
                    break;
                    
                case OpCode::Set:
                    // Set current cell to value
                    mov(byte [rbx], inst.arg);
                    break;
                    
                case OpCode::Output:
                    // Linux write syscall: write(1, buffer, 1)
                    mov(rax, 1);   // syscall number: write
                    mov(rdi, 1);   // arg0: fd = stdout
                    mov(rsi, rbx); // arg1: buf = current cell pointer
                    mov(rdx, 1);   // arg2: count = 1 byte
                    syscall();
                    break;
                    
                case OpCode::Input:
                    // Linux read syscall: read(0, buffer, 1)
                    mov(rax, 0);   // syscall number: read
                    mov(rdi, 0);   // arg0: fd = stdin
                    mov(rsi, rbx); // arg1: buf = current cell pointer
                    mov(rdx, 1);   // arg2: count = 1 byte
                    syscall();
                    break;
                    
                case OpCode::LoopStart:
                    // Mark start of loop and test
                    L(loop_starts[inst.arg]);
                    cmp(byte [rbx], 0);
                    je(loop_ends[inst.arg]);
                    break;
                    
                case OpCode::LoopEnd:
                    // Jump back to start if non-zero
                    cmp(byte [rbx], 0);
                    jne(loop_starts[inst.arg]);
                    L(loop_ends[inst.arg]);
                    break;
            }
        }
        
        // -------- EPILOGUE --------
        pop(rbx);  // Restore rbx
        ret();
    }
};


// **Future Optimizations (TODO):**
//   - [->+<] = Move-add pattern (cell[1] += cell[0], cell[0] = 0)
//   - [->++<] = Multiply pattern (cell[1] += cell[0] * 2)
//   - Dead code elimination
//   - Constant propagation