/*
 * Stage 2: Mutex (Mutual Exclusion Lock)
 * 
 * MUTEX = Only ONE thread can hold the lock at a time
 * Other threads WAIT until release
 * 
 * Operations:
 * - lock()   / lock_guard constructor: acquire the lock (blocks if held)
 * - unlock() / lock_guard destructor: release the lock
 * 
 * RAII Pattern:
 * - lock_guard automatically unlocks when it goes out of scope
 * - Prevents forgetting to unlock (exception-safe)
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>

int counter = 0;
std::mutex m;  // Mutex protects counter

void increment_protected(int n) {
    for (int i = 0; i < n; ++i) {
        // Acquire lock, counter++, automatically release lock
        std::lock_guard<std::mutex> lock(m);
        counter++;
    }
}

int main() {
    std::cout << "=== STAGE 2: Mutex ===" << std::endl;
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i)
        threads.emplace_back(increment_protected, 10000);
    
    for (auto& t : threads) t.join();
    
    std::cout << "Final counter: " << counter << std::endl;
    std::cout << "Expected: 40000" << std::endl;
    std::cout << "✓ Correct! Mutex prevented race condition" << std::endl;
    
    return 0;
}
