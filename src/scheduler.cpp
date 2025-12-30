/* src/scheduler.cpp */
#include "../include/threads.hpp"
#include <iostream>
#include <deque>
#include <vector>
#include <cstdlib>

// --- Internal Structures ---

struct TCB {
    uint64_t* stack_ptr;
    uint64_t* stack_base;
    int id;
};

// Declare the assembly function
extern "C" void ctx_switch(uint64_t** old_sp, uint64_t* new_sp);

// --- Global State ---

static TCB* current_thread = nullptr;
static std::deque<TCB*> run_queue;
static std::vector<TCB*> zombie_queue; // Threads that have finished
static int next_thread_id = 0;

// --- Helper Functions ---

// This is the wrapper! The CPU "wakes up" here.
// We cheat and pass the user function pointer in register x19 (a callee-saved reg)
// so it survives the context switch.
void thread_entry() {
    // 1. Retrieve the user function.
    // In our spawn() function, we will effectively hide the function pointer
    // inside the saved context for x19.
    void (*task)();
    
    // We need inline assembly to read x19 because C++ doesn't let us touch it directly.
    asm volatile("mov %0, x19" : "=r"(task));

    // 2. Run the user task
    task();

    // 3. Thread Exit (The fix for the crash!)
    // When the user function returns, we come here.
    // We mark the current thread as dead and yield forever.
    
    // Move current to zombie list to be cleaned up
    zombie_queue.push_back(current_thread);

    // If there are other threads, switch to them.
    if (!run_queue.empty()) {
        TCB* next = run_queue.front();
        run_queue.pop_front();
        
        TCB* old = current_thread;
        current_thread = next;
        
        ctx_switch(&old->stack_ptr, next->stack_ptr);
    } 
    
    // If no threads left, we can't really "return" because the main thread
    // is stuck in the run() loop. For this simple version, we just exit the process.
    exit(0);
}


// --- Public API Implementation ---

namespace Threads {

    void init() {
        // Capture the main thread
        TCB* main_tcb = new TCB{nullptr, nullptr, next_thread_id++};
        current_thread = main_tcb;
    }

    void spawn(void (*entry_point)()) {
        TCB* tcb = new TCB();
        tcb->id = next_thread_id++;
        
        // 64KB Stack
        const int STACK_SIZE = 64 * 1024;
        char* stack = new char[STACK_SIZE];
        tcb->stack_base = (uint64_t*)stack;

        // Point to top (High Address)
        uint64_t* sp = (uint64_t*)(stack + STACK_SIZE);

        // --- THE FORGE (ARM64) ---
        // We simulate pushing 12 registers (x19..x30).
        // The stack grows DOWN, so the last thing pushed (x29, x30) 
        // ends up at the lowest address (sp[0], sp[1]).

        sp -= 12;

        // 1. Set the Return Address (LR / x30) to point to our wrapper.
        // In the assembly, we pushed x29,x30 LAST. So they are at the bottom.
        // sp[0] = x29 (Frame Pointer)
        // sp[1] = x30 (Link Register) -> This must be thread_entry
        sp[1] = (uint64_t)thread_entry;

        // 2. Set the Argument (x19) to be the user's function.
        // In the assembly, we pushed x19,x20 FIRST. So they are at the top.
        // sp[10] = x19 -> This must be entry_point
        // sp[11] = x20
        sp[10] = (uint64_t)entry_point;

        tcb->stack_ptr = sp;
        run_queue.push_back(tcb);
    }

    void yield() {
        TCB* old = current_thread;
        run_queue.push_back(old);

        TCB* next = run_queue.front();
        run_queue.pop_front();

        current_thread = next;
        ctx_switch(&old->stack_ptr, next->stack_ptr);
    }

    void run() {
        // Simple polling loop: keep running as long as there are tasks
        while (!run_queue.empty()) {
            yield(); // Just keep yielding to the queue
        }
    }

} // namespace