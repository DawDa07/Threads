/* src/main.cpp */
#include "../include/threads.hpp"
#include <iostream>

void thread_1() {
    std::cout << "Thread 1: Started!" << std::endl;
    Threads::yield();
    std::cout << "Thread 1: Running again..." << std::endl;
    Threads::yield();
    std::cout << "Thread 1: Finishing! (Should exit cleanly)" << std::endl;
}

void thread_2() {
    std::cout << "Thread 2: Started!" << std::endl;
    Threads::yield();
    std::cout << "Thread 2: Finishing!" << std::endl;
}

int main() {
    std::cout << "Main: Init..." << std::endl;
    Threads::init();

    Threads::spawn(thread_1);
    Threads::spawn(thread_2);

    std::cout << "Main: Running threads..." << std::endl;
    Threads::run();

    std::cout << "Main: Done!" << std::endl;
    return 0;
}