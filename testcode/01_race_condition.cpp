/*
 * Stage 1: Race Condition (The Problem)
 * 
 * counter++ is NOT atomic (not a single CPU instruction):
 * 1. READ counter from memory
 * 2. ADD 1
 * 3. WRITE back to memory
 * 
 * With multiple threads, they interleave:
 * Thread A: READ (5) -> Thread B: READ (5)
 * Thread A: ADD -> Thread B: ADD
 * Thread A: WRITE (6) -> Thread B: WRITE (6)
 * Result: 6 instead of 7 (LOST UPDATE)
 */

#include <iostream>
#include <thread>
#include <vector>

int counter = 0;  // Shared, unprotected

void increment(int n) {
    for (int i = 0; i < n; ++i) {
        counter++;  // RACE CONDITION: not atomic
    }
}

int main() {
    std::cout << "=== STAGE 1: Race Condition ===" << std::endl;
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i)
        threads.emplace_back(increment, 10000);
    
    for (auto& t : threads) t.join();
    
    std::cout << "Final counter: " << counter << std::endl;
    std::cout << "Expected: 40000" << std::endl;
    std::cout << "Lost increments due to race condition" << std::endl;
    
    return 0;
}
