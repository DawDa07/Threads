/* include/threads.hpp */
#pragma once
#include <cstdint>

namespace Threads {

    // Initialize the library (Must be called first)
    void init();

    // Create a new thread
    // entry_point: The function the thread should run
    void spawn(void (*entry_point)());

    // Voluntarily give up CPU to the next thread
    void yield();

    // Start executing threads (Blocks until all threads are done)
    void run();

} // namespace Threads