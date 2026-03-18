
/*
 * Stage 5: Monitor Pattern Using Semaphores
 * 
 * MONITOR = Synchronization construct combining:
 * 1. Mutex for mutual exclusion
 * 2. Condition variables (as semaphores) for signaling
 * 
 * Basic idea:
 * - Only ONE thread in monitor at a time (mutex)
 * - When thread can't proceed, it waits on a semaphore
 * - Other threads signal when condition changes
 * 
 * Example: Bounded Buffer (queue with max size)
 * - Producers wait if buffer FULL (need empty slot)
 * - Consumers wait if buffer EMPTY (need item)
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <vector>

// ============================================================
// Monitor: Bounded Buffer using Semaphores
// ============================================================

class BoundedBuffer {
private:
    std::queue<int> buffer;
    const int MAX_SIZE = 3;
    
    // Three semaphores:
    // - mutex: ensures only 1 thread in critical section
    // - not_empty: signals that buffer has items (for consumer)
    // - not_full: signals that buffer has space (for producer)
    
    std::mutex m;
    std::condition_variable not_empty;  // Wait if buffer is empty
    std::condition_variable not_full;   // Wait if buffer is full
    
public:
    // Put item in buffer
    // Blocks if buffer is FULL
    void put(int item) {
        std::unique_lock<std::mutex> lock(m);
        
        // Wait while buffer is FULL
        while (buffer.size() >= MAX_SIZE) {
            not_full.wait(lock);  // Release lock and wait
        }
        
        // Critical section: Add item
        buffer.push(item);
        std::cout << "Put " << item << " (size=" << buffer.size() << ")" << std::endl;
        
        // Signal consumers that buffer is not empty
        not_empty.notify_one();
        // lock automatically released
    }
    
    // Get item from buffer
    // Blocks if buffer is EMPTY
    int get() {
        std::unique_lock<std::mutex> lock(m);
        
        // Wait while buffer is EMPTY
        while (buffer.empty()) {
            not_empty.wait(lock);  // Release lock and wait
        }
        
        // Critical section: Remove item
        int item = buffer.front();
        buffer.pop();
        std::cout << "Got " << item << " (size=" << buffer.size() << ")" << std::endl;
        
        // Signal producers that buffer is not full
        not_full.notify_one();
        return item;
    }
};

// ============================================================
// Usage Example
// ============================================================

BoundedBuffer buf;

void producer(int id) {
    for (int i = 1; i <= 3; ++i) {
        int item = id * 100 + i;
        std::cout << "Producer " << id << ": putting " << item << std::endl;
        buf.put(item);
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void consumer(int id) {
    for (int i = 0; i < 3; ++i) {
        std::cout << "Consumer " << id << ": getting..." << std::endl;
        int item = buf.get();
        std::cout << "Consumer " << id << ": got " << item << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}

int main() {
    std::cout << "=== STAGE 5: Monitor Pattern with Semaphores ===" << std::endl;
    std::cout << "Bounded buffer (max size=3)" << std::endl;
    std::cout << "2 producers + 2 consumers" << std::endl << std::endl;
    
    std::vector<std::thread> threads;
    
    // Start producers
    threads.emplace_back(producer, 1);
    threads.emplace_back(producer, 2);
    
    // Start consumers
    threads.emplace_back(consumer, 1);
    threads.emplace_back(consumer, 2);
    
    for (auto& t : threads) t.join();
    
    std::cout << "\n✓ Monitor pattern synchronized producer-consumer!" << std::endl;
    
    return 0;
}
