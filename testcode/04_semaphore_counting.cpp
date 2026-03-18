/*
 * Stage 4: Counting Semaphore (Counter > 1)
 * 
 * COUNTING SEMAPHORE = Manage N identical resources
 * - Counter value can be 0, 1, 2, ..., N, ...
 * - wait()   / P(): Decrement, block if reaches 0
 * - signal() / V(): Increment, wake waiting thread
 * 
 * DIFFERENCE FROM BINARY SEMAPHORE:
 * - Binary: counter is 0 or 1 (signaling pattern)
 * - Counting: counter is N (resource pool of N items)
 * 
 * EXAMPLE: 3 workers, 5 database connections available
 * - Counting semaphore initialized with 5
 * - Thread 1 waits, decrements to 4, gets connection
 * - Thread 2 waits, decrements to 3, gets connection
 * - Thread 3 waits, decrements to 2, gets connection
 * - If count reaches 0, new threads WAIT for someone to signal()
 * 
 * Use case: Pool of threads with limited shared resources
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>

// Counting semaphore implementation
class CountingSemaphore {
    int count;
    std::mutex m;
    std::condition_variable cv;
    
public:
    explicit CountingSemaphore(int c) : count(c) {}
    
    // Decrement counter, block if 0
    void wait() {
        std::unique_lock<std::mutex> lock(m);
        while (count == 0)
            cv.wait(lock);
        count--;
    }
    
    // Increment counter, notify one waiter
    void signal() {
        std::unique_lock<std::mutex> lock(m);
        count++;
        cv.notify_one();
    }
};

// Example: 3 database connections available
CountingSemaphore db_connections(3);

void worker_thread(int id) {
    std::cout << "Worker " << id << ": waiting for database connection..." << std::endl;
    
    // Wait for available connection
    db_connections.wait();
    std::cout << "Worker " << id << ": got connection, executing query" << std::endl;
    
    // Simulate database work
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    std::cout << "Worker " << id << ": releasing connection" << std::endl;
    db_connections.signal();  // Release connection for next thread
}

int main() {
    std::cout << "=== STAGE 4: Counting Semaphore ===" << std::endl;
    std::cout << "Managing 3 database connections for 5 worker threads" << std::endl << std::endl;
    
    // Create 5 threads but only 3 connections available
    std::vector<std::thread> threads;
    for (int i = 1; i <= 5; ++i)
        threads.emplace_back(worker_thread, i);
    
    for (auto& t : threads) t.join();
    
    std::cout << "\n✓ Counting semaphore managed resource pool!" << std::endl;
    
    return 0;
}
