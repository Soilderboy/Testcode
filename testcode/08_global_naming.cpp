/*
 * Stage 8: Global Naming
 * 
 * GLOBAL NAMING = Centralized namespace for all processes/services
 * 
 * How it works:
 * - Single global registry (name server)
 * - All services register with unique global name
 * - All clients query global nameserver first
 * - Then communicate with discovered service
 * 
 * Characteristics:
 * - Loosely coupled: services discovered at runtime
 * - Services can appear/disappear dynamically
 * - Single point of management (nameserver)
 * - Common in: DNS, LDAP, service registries (Consul, etcd)
 * 
 * Example: Global nameserver with multiple services
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <string>
#include <map>
#include <vector>
#include <memory>

// ============================================================
// Named Port
// ============================================================

class ServicePort {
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
// Service Entry in Global Registry
// ============================================================

struct ServiceEntry {
    std::string name;           // Unique global name
    std::string type;           // Service type (e.g., "database", "logger")
    std::shared_ptr<ServicePort> port;  // Communication port
    std::string location;       // Where it is (for info)
};

// ============================================================
// Global Name Server (Registry)
// ============================================================

class GlobalNameServer {
private:
    std::map<std::string, ServiceEntry> registry;  // name -> entry
    std::mutex m;
    
public:
    // Register service globally
    void register_service(const std::string& name, const std::string& type,
                         std::shared_ptr<ServicePort> port) {
        std::lock_guard<std::mutex> lock(m);
        registry[name] = {name, type, port, "local"};
        std::cout << "[Global Registry] Registered: " << name 
                  << " (type: " << type << ")" << std::endl;
    }
    
    // Lookup service by global name
    ServiceEntry* lookup_service(const std::string& name) {
        std::lock_guard<std::mutex> lock(m);
        auto it = registry.find(name);
        if (it != registry.end())
            return &it->second;
        return nullptr;
    }
    
    // Find services by type
    std::vector<ServiceEntry*> find_services_by_type(const std::string& type) {
        std::lock_guard<std::mutex> lock(m);
        std::vector<ServiceEntry*> results;
        for (auto& [name, entry] : registry) {
            if (entry.type == type)
                results.push_back(&entry);
        }
        return results;
    }
    
    // List all services
    void list_services() {
        std::lock_guard<std::mutex> lock(m);
        std::cout << "[Global Registry] Registered services:" << std::endl;
        for (auto& [name, entry] : registry) {
            std::cout << "  - " << name << " (type: " << entry.type << ")" << std::endl;
        }
    }
};

// Global nameserver (single instance for entire system)
GlobalNameServer global_nameserver;

// ============================================================
// Service: Registers globally, receives requests
// ============================================================

void service_thread(const std::string& service_name, const std::string& service_type) {
    auto port = std::make_shared<ServicePort>();
    
    // Register with global nameserver
    global_nameserver.register_service(service_name, service_type, port);
    
    std::cout << "[" << service_name << "] Running..." << std::endl;
    
    for (int i = 0; i < 2; ++i) {
        std::string msg = port->receive();
        std::cout << "[" << service_name << "] Received: " << msg << std::endl;
    }
}

// ============================================================
// Client: Queries global nameserver, finds service
// ============================================================

void client_thread(int id, const std::string& service_type) {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    std::cout << "[Client " << id << "] Looking for service type: '" 
              << service_type << "'" << std::endl;
    
    // Query global nameserver: find services of type "database"
    auto services = global_nameserver.find_services_by_type(service_type);
    
    if (services.empty()) {
        std::cout << "[Client " << id << "] Error: no service of type '" 
                  << service_type << "' found!" << std::endl;
        return;
    }
    
    // Pick first available service
    ServiceEntry* service = services[0];
    std::string msg = "Request from Client " + std::to_string(id);
    
    std::cout << "[Client " << id << "] Found service: " << service->name 
              << ", sending: " << msg << std::endl;
    service->port->send(msg);
}

int main() {
    std::cout << "=== STAGE 8: Global Naming ===" << std::endl;
    std::cout << "Central nameserver, dynamic service discovery" << std::endl << std::endl;
    
    // Start services - each registers with global nameserver
    std::thread db1(service_thread, "database-1", "database");
    std::thread db2(service_thread, "database-2", "database");
    std::thread logger(service_thread, "logger-1", "logger");
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // Show what's registered
    global_nameserver.list_services();
    std::cout << std::endl;
    
    // Start clients - each queries nameserver to find services
    std::vector<std::thread> clients;
    clients.emplace_back(client_thread, 1, "database");
    clients.emplace_back(client_thread, 2, "database");
    clients.emplace_back(client_thread, 3, "logger");
    clients.emplace_back(client_thread, 4, "logger");
    
    db1.join();
    db2.join();
    logger.join();
    for (auto& c : clients) c.join();
    
    std::cout << "\n✓ Global naming: services discovered through central registry!" << std::endl;
    
    return 0;
}
