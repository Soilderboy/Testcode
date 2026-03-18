/*
 * Stage 3: Binary Semaphore (Counter = 0 or 1)
 * 
 * SEMAPHORE = Counter-based synchronization
 * 
 * Binary Semaphore:
 * - Counter is 0 or 1
 * - wait()   / P(): Decrement counter, block if becomes negative
 * - signal() / V(): Increment counter, wake one waiting thread
 * 
 * KEY DIFFERENCE FROM MUTEX:
 * - Mutex: owned by thread that locked it
 * - Semaphore: any thread can signal() what another waits on
 * 
 * Use case: Thread A waits for Thread B to signal completion
 * (not about locking a resource, but about signaling an event)
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

// Simple binary semaphore implementation
class BinarySemaphore {
    int count;
    std::mutex m;
    std::condition_variable cv;
    
public:
    explicit BinarySemaphore(int c = 0) : count(c) {}
    
    // Decrement counter, block if 0
    void wait() {
        std::unique_lock<std::mutex> lock(m);
        while (count == 0)
            cv.wait(lock);  // Release lock, wait for notification
        count--;
    }
    
    // Increment counter, notify one waiter
    void signal() {
        std::unique_lock<std::mutex> lock(m);
        count++;
        cv.notify_one();  // Wake up ONE waiting thread
    }
};

BinarySemaphore ready(0);  // Initially 0 (not ready)
std::string message = "";

void worker() {
    // Wait for main thread to signal
    ready.wait();
    std::cout << "Worker received: " << message << std::endl;
}

int main() {
    std::cout << "=== STAGE 3: Binary Semaphore ===" << std::endl;
    
    // Create worker thread (will block on ready.wait())
    std::thread t(worker);
    
    // Do some work
    std::cout << "Main: doing some work..." << std::endl;
    message = "Hello from main!";
    
    // Signal the worker that it's ready
    std::cout << "Main: signaling worker" << std::endl;
    ready.signal();  // Wakes up the worker from wait()
    
    t.join();
    std::cout << "✓ Semaphore signaling worked!" << std::endl;
    
    return 0;
}
