Here is the unified markdown format combining **Phase 0.2: System Design Map** alongside the detailed **Structural Component Matrix**, mapped clearly so you can use it for your local files and your eventual GitHub documentation.

Per **Rule 1**, zero lines of project code have been generated.

---

````markdown
# 🗺️ Phase 0.2: End-to-End System Design Map

Building a high-performance Redis clone means building a specialized state machine. Data arrives as raw electrical signals over a network interface card, passes through several abstract software boundaries inside our application, and ultimately transforms into structural modifications inside the computer's volatile memory (RAM).

---

## 1. The Dynamic Flow Matrix (Data Lifecycle)

The following schematic maps out the processing loop of a single client interaction as it penetrates each tier of the architecture:

```text
 +-----------------------------------------------------------------------------------------+
 |                                   THE DATA LIFECYCLE                                    |
 +-----------------------------------------------------------------------------------------+

   [1. Client CLI]            ---> Transmits structured raw protocol text: "*3\r\n$3\r\nSET\r\n..."
         |
         v
   [2. Network Engine]        ---> Monitors network sockets via Event Multiplexing (epoll/poll).
         |                         Reads unparsed bytes into an explicit network string buffer.
         v
   [3. RESP Parser]           ---> Scans raw text buffers line-by-line using zero-copy Memory Views.
         |                         Transforms fragmented byte regions into an internal "RedisCommand" object.
         v
   [4. Command Router]        ---> Validates command context name ("SET") and structural argument parity.
         |                         Dispatches the abstract payload variables to the designated execution hub.
         v
   [5. Storage Engine]        ---> Resolves resource isolation (Locks). Alters the Core Hash Map.
         |                         Safely registers transaction metadata into the durability log (AOF).
         v
   [6. Network Response]      ---> Normalizes server output ("+OK\r\n") and streams back down the socket.
```
````

---

## 2. Structural Component Matrix

To maintain clean architecture and prevent monolithic feature creep, the software core is broken down into four completely decoupled engine subsystems:

### A. The Networking & Sockets Layer

- **Role:** Acts as the low-level wrapper interface to the OS TCP kernel stack.
- **Responsibilities:**
- Binds the application to an explicit system network address and interface port (e.g., `127.0.0.1:6379`).
- Manages raw non-blocking system handles (File Descriptors) for thousands of concurrent client connections.
- Continuously drains incoming system network buffers into string stream variables without analyzing data payloads.

### B. The Protocol Parsing Framework (`RespParser`)

- **Role:** The analytical syntax translator of the database server.
- **Responsibilities:**
- Sequentially walks through fragmented byte packets looking for explicit RESP tokens (`*`, `$`, `:`, `+`, `-`).
- Isolates explicit parameter boundaries using modern zero-copy memory arrays.
- Validates protocol integrity on the fly; strips framing layout flags (`\r\n`), packages arrays into an abstract data token object, and flushes used text segments from the main memory stream.

### C. The Central Dispatch Hub (Router)

- **Role:** The logical operations coordinator.
- **Responsibilities:**
- Houses a micro-lookup table mapping explicit string keys (e.g., `"SET"`, `"GET"`, `"EXISTS"`) to explicit object member functions.
- Inspects incoming parsed token objects to ensure command syntax criteria are met (e.g., verifying that a `"SET"` action passes at least a key parameter and a value parameter).
- Rejects faulty structural inputs with unified, formatted protocol error blocks before they interact with internal core states.

### D. The Synchronized Core (`StorageEngine`)

- **Role:** In-memory high-density data repository and tracking node.
- **Responsibilities:**
- Coordinates a multi-threaded high-performance hash mapping engine (`std::unordered_map`).
- Enforces thread-isolation guarantees via shared reading/exclusive writing mutex locking structures.
- Integrates an independent background thread manager to continuously evaluate key Time-to-Live (TTL) variables and purge expired fields via a custom Least Recently Used (LRU) memory optimization matrix.

---

## 3. Advanced Terminology Glossary

### 1. Network Sockets

- **Definition:** An abstract resource handle provided by the operating system kernel. It binds an explicit network address (IP) and data channel identifier (Port), allowing separate runtime processes across the globe to stream data directly into our application process memory.

### 2. Memory Views (`std::string_view`)

- **Definition:** A high-performance feature introduced in Modern C++. Traditionally, manipulating or slicing text patterns requires allocating new, expensive heaps of memory to store copy-clones. A `std::string_view` acts as an ultra-lightweight pair of virtual glasses that securely points to a pre-existing memory index, providing substring parsing at zero allocation cost.

### 3. Event Multiplexing

- **Definition:** An asynchronous OS architectural model. Instead of spawning an individual operating system execution thread for every connected user (which scales horribly and exhausts memory via context switching), Event Multiplexing allows one single thread to watch thousands of dormant connections simultaneously. The operating system alerts our application _only_ when a specific connection officially has data ready to process.

```

```
