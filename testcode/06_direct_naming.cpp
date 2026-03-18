/*
 * Stage 6: Direct Naming
 * 
 * DIRECT NAMING = Threads/processes directly name each other
 * 
 * How it works:
 * - Thread A knows the identity of Thread B
 * - Thread A sends message directly to Thread B's mailbox
 * - Thread B receives from its known mailbox
 * 
 * Characteristics:
 * - Tight coupling (sender must know receiver)
 * - Simple, no registry needed
 * - Common in: network sockets (IP:port), shared memory
 * 
 * Example: Client directly sends to Server's mailbox
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <string>
#include <vector>

// ============================================================
// Simple Mailbox for Direct Communication
// ============================================================

class Mailbox {
private:
    std::queue<std::string> messages;
    std::mutex m;
    std::condition_variable cv;
    
public:
    void send(const std::string& msg) {
        std::unique_lock<std::mutex> lock(m);
        messages.push(msg);
        cv.notify_one();
    }
    
    std::string receive() {
        std::unique_lock<std::mutex> lock(m);
        while (messages.empty())
            cv.wait(lock);
        std::string msg = messages.front();
        messages.pop();
        return msg;
    }
};

// ============================================================
// Server with known mailbox (Thread B)
// ============================================================

Mailbox server_mailbox;  // Globally known - clients send here directly

void server() {
    std::cout << "[Server] Started, waiting for messages..." << std::endl;
    for (int i = 0; i < 3; ++i) {
        std::string msg = server_mailbox.receive();
        std::cout << "[Server] Received: " << msg << std::endl;
    }
}

// ============================================================
// Client with known server (Thread A)
// ============================================================

void client(int id) {
    std::string msg = "Hello from Client " + std::to_string(id);
    std::cout << "[Client " << id << "] Sending: " << msg << std::endl;
    
    // Send directly to globally known server_mailbox
    server_mailbox.send(msg);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

int main() {
    std::cout << "=== STAGE 6: Direct Naming ===" << std::endl;
    std::cout << "Clients directly send to Server's known mailbox" << std::endl << std::endl;
    
    std::thread srv(server);
    std::vector<std::thread> clients;
    
    for (int i = 1; i <= 3; ++i)
        clients.emplace_back(client, i);
    
    srv.join();
    for (auto& c : clients) c.join();
    
    std::cout << "\n✓ Direct naming: senders knew server's mailbox address!" << std::endl;
    
    return 0;
}
