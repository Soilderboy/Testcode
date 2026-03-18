# Synchronization Primitives: Mutex & Semaphore

Code-focused educational examples for learning mutexes and semaphores.

## Examples

### 1. Race Condition (01_race_condition.cpp)
Baseline: what happens without synchronization
- `counter++` is NOT atomic
- Multiple threads interleave their operations
- Result: Lost updates, incorrect final value

### 2. Mutex (02_mutex_basic.cpp)
Mutual exclusion lock
- Only ONE thread holds lock at a time  
- `std::lock_guard` - RAII pattern (auto-unlock)
- Protects critical section from concurrent access
- Fixes the race condition

### 3. Binary Semaphore (03_semaphore_binary.cpp)
Counter = 0 or 1, for signaling between threads
- `wait()`: decrement, block if 0
- `signal()`: increment, wake one waiter
- Different from mutex: not about ownership, about signaling
- Example: Thread A waits for Thread B to complete

### 4. Counting Semaphore (04_semaphore_counting.cpp)
Counter = N, for managing resource pools
- Multiple threads can hold resources concurrently
- Example: 3 database connections, 5 worker threads
- When count reaches 0, threads wait for others to signal()

### 5. Monitor Pattern (05_monitor_with_semaphores.cpp)
Higher-level synchronization: mutex + condition variables
- Monitor = critical section + wait/signal conditions
- Example: Bounded buffer (producer-consumer with max size)
- Producers wait if buffer FULL, consumers wait if EMPTY
- Demonstrates real-world synchronization pattern

### 6. Direct Naming (06_direct_naming.cpp)
Threads communicate by directly knowing each other's address
- Server has globally known mailbox
- Clients send directly to that mailbox
- Tight coupling but simple
- Example: Multiple clients → single server mailbox

### 7. Port Naming (07_port_naming.cpp)
Named receive ports with local naming service
- Each process creates named port (e.g., "database", "logger")
- Clients lookup port by name
- Loose coupling, local registry
- Example: Multiple servers with different named ports

### 8. Global Naming (08_global_naming.cpp)
Centralized global registry for all services
- Services register with global nameserver
- Clients query nameserver to discover services
- Dynamic service discovery at runtime
- Example: Multiple databases/loggers, clients find them by type

---

## Compile & Run

```bash
# Compile each:
g++ -std=c++17 -pthread 01_race_condition.cpp -o race
g++ -std=c++17 -pthread 02_mutex_basic.cpp -o mutex
g++ -std=c++17 -pthread 03_semaphore_binary.cpp -o binsem
g++ -std=c++17 -pthread 04_semaphore_counting.cpp -o counsem
g++ -std=c++17 -pthread 05_monitor_with_semaphores.cpp -o monitor
g++ -std=c++17 -pthread 06_direct_naming.cpp -o direct
g++ -std=c++17 -pthread 07_port_naming.cpp -o ports
g++ -std=c++17 -pthread 08_global_naming.cpp -o global

# Run:
./race      # Shows lost updates
./mutex     # Shows correct result with protection
./binsem    # Shows thread signaling pattern
./counsem   # Shows resource pool management
./monitor   # Shows bounded buffer (producer-consumer pattern)
./direct    # Direct communication (globally known mailbox)
./ports     # Port naming (named receive ports)
./global    # Global naming (service registry with discovery)
```

---

## Naming Schemes

| Scheme | Coupling | Known By | Discovery | Setup |
|--------|----------|----------|-----------|-------|
| **Direct** | Tight | Hardcoded address | None (compile-time) | Simple global |
| **Port** | Loose | Port name | Local registry | Moderately complex |
| **Global** | Very Loose | Service type | Central nameserver | Complex but flexible |

### Direct Naming Pattern
- Sender: "I know server_mailbox exists globally"
- No registry needed, hard-coded references
- Good for: tightly-coupled systems, embedded systems

### Port Naming Pattern  
- Sender: "I'll ask who has a 'database' port?"
- Local registry, services register their port names
- Good for: plugin architecture, modular systems

### Global Naming Pattern
- Sender: "Find me ANY service of type 'database'"
- Central nameserver, dynamic discovery
- Good for: microservices, distributed systems, cloud

---

## Communication Comparison

```
DIRECT NAMING:
Client → (hardcoded) → server_mailbox
         (at compile time)

PORT NAMING:
Client → PortRegistry → lookup("database") → database_port
                                                    ↓
                        Server Port #1
                        Server Port #2

GLOBAL NAMING:
Client → GlobalNameServer → discover type:"database"
                            → [service-1, service-2]
                                        ↓
                    Global Registry Entry
                    Global Registry Entry
```

| Primitive | Counter | Use Case |
|-----------|---------|----------|
| **Mutex** | 1 | Protect critical section |
| **Binary Semaphore** | 0 or 1 | Signal/wait between threads |
| **Counting Semaphore** | 0 to N | Manage N resources |
| **Monitor** | N/A | Mutex + conditions (structured approach) |
| **Direct Naming** | N/A | Hardcoded global mailbox |
| **Port Naming** | N/A | Named service ports with local registry |
| **Global Naming** | N/A | Centralized service discovery |

---

## Key Code Patterns

**Mutex (locking):**
```cpp
std::mutex m;
{
    std::lock_guard<std::mutex> lock(m);
    // Only one thread here
}  // Auto-unlock
```

**Binary Semaphore (signaling):**
```cpp
BinarySemaphore sem(0);  // Initially not signaled
// Thread A:
sem.wait();     // Blocks until Thread B signals

// Thread B:
sem.signal();   // Wakes Thread A
```

**Counting Semaphore (resource pool):**
```cpp
CountingSemaphore pool(3);  // 3 resources
// Thread A:
pool.wait();    // Take resource (count: 3→2)
// ... use resource ...
pool.signal();  // Release resource (count: 2→3)
```

**Monitor (bounded buffer):**
```cpp
std::unique_lock<std::mutex> lock(m);
while (condition_not_met)
    cv.wait(lock);  // Release lock and wait

// Do work
cv.notify_one();    // Signal other thread
// lock auto-releases
```