/*
 * Stage 7: Port Naming
 * 
 * PORT NAMING = Processes have named receive ports/endpoints
 * 
 * How it works:
 * - Each process creates a named receive port (mailbox)
 * - Processes register their port name
 * - Senders query: "what's the port for service X?"
 * - Sender sends to that port name
 * 
 * Characteristics:
 * - Decoupling: sender doesn't know receiver, just service name
 * - Receiver can change, sender still sends to port name
 * - Common in: message brokers, RPC systems
 * 
 * Example: Multiple servers, clients send to port name
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <string>
#include <map>
#include <vector>

// ============================================================
// Named Port (Mailbox with name)
// ============================================================

class NamedPort {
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
// Port Naming Service (Registry)
// ============================================================

class PortNamingService {
private:
    std::map<std::string, NamedPort*> ports;
    std::mutex m;
    
public:
    // Register a named port
    void register_port(const std::string& name, NamedPort* port) {
        std::lock_guard<std::mutex> lock(m);
        ports[name] = port;
        std::cout << "[Naming Service] Registered port: " << name << std::endl;
    }
    
    // Lookup a port by name
    NamedPort* lookup_port(const std::string& name) {
        std::lock_guard<std::mutex> lock(m);
        auto it = ports.find(name);
        if (it != ports.end())
            return it->second;
        return nullptr;
    }
};

// Global naming service
PortNamingService naming_service;

// ============================================================
// Server creates a named receive port
// ============================================================

void server(const std::string& port_name) {
    NamedPort my_port;
    
    // Register port with naming service
    naming_service.register_port(port_name, &my_port);
    
    std::cout << "[Server] Started on port '" << port_name << "'" << std::endl;
    for (int i = 0; i < 2; ++i) {
        std::string msg = my_port.receive();
        std::cout << "[Server on " << port_name << "] Received: " << msg << std::endl;
    }
}

// ============================================================
// Client sends to named port (doesn't know server details)
// ============================================================

void client(const std::string& port_name, int id) {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    // Lookup port by name
    NamedPort* port = naming_service.lookup_port(port_name);
    if (port) {
        std::string msg = "Message from Client " + std::to_string(id);
        std::cout << "[Client " << id << "] Sending to port '" << port_name 
                  << "': " << msg << std::endl;
        port->send(msg);
    } else {
        std::cout << "[Client " << id << "] Error: port '" << port_name 
                  << "' not found!" << std::endl;
    }
}

int main() {
    std::cout << "=== STAGE 7: Port Naming ===" << std::endl;
    std::cout << "Servers register ports, clients send to port names" << std::endl << std::endl;
    
    // Start two servers on different named ports
    std::thread srv1(server, "database");
    std::thread srv2(server, "logger");
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // Clients send to named ports (don't know which thread is running them)
    std::vector<std::thread> clients;
    clients.emplace_back(client, "database", 1);
    clients.emplace_back(client, "database", 2);
    clients.emplace_back(client, "logger", 3);
    clients.emplace_back(client, "logger", 4);
    
    srv1.join();
    srv2.join();
    for (auto& c : clients) c.join();
    
    std::cout << "\n✓ Port naming: clients sent by service name, not thread identity!" << std::endl;
    
    return 0;
}
