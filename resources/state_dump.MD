---
# 📂 REDIS C++ PROJECT STATE DUMP

## 1. Project Rules

1. **No Unprompted Code Generation:** Never generate code without explicit permission. Always ask first.


2.
**Accessible Explanations:** Explain all advanced C++ and systems programming terms tailored for a beginner-to-intermediate level so they can be used for your GitHub documentation.


3.
**Session Tracking:** Maintain a tracker sheet across contexts.


4.
**Design-First Architecture:** Provide a comprehensive system design and mind map before beginning any stage.


5.
**Environment Configuration First:** Setup the compilation toolchain and local environment configuration before building.
---

## 2. Active Tracker Sheet

| Phase / Task              | Status         | Description                                    | Notes / Context                              |
| ------------------------- | -------------- | ---------------------------------------------- | -------------------------------------------- |
| **0. Remote Workspace**   | 🟢 Completed   | Establish session persistence strategy         | Settled on the "State Dump" method.          |
| **0.1 Environment Setup** | 🟢 Completed   | Configure compiler, tools, and build toolchain | **g++ 15.2.0 verified globally on Windows!** |
| **0.2 System Design**     | 🟢 Completed   | Build visually mapped architectural mind map   | Fully consolidated with Component Matrix.    |
| **1. RESP Parser**        | 🟥 Not Started | Parse incoming Redis bytes to command objects  | Zero code generated yet.                     |
| **2. Storage Engine**     | 🟥 Not Started | Core hash map and eviction logic               | Will be designed for high throughput.        |
| **3. Network Engine**     | 🟥 Not Started | Asynchronous OS-level multi-threading          | Deep dive into kernel features (`epoll`).    |
| **4. Persistence (AOF)**  | 🟥 Not Started | Data durability layer                          | Designing write-ahead logs.                  |

---

## 3. High-Level System Architecture Mind Map

```
                      +---------------------------------------+
                      |          CLIENT (redis-cli)           |
                      +---------------------------------------+
                                          |
                                    (RESP Stream)
                                          v
+-----------------------------------------------------------------------------+
|                                CORE SERVER                                  |
|                                                                             |
|  +--------------------+      +--------------------+      +---------------+  |
|  |   NETWORK ENGINE   | ---> |    RESP PARSER     | ---> | COMMAND ROUTE |  |
|  |  (epoll / Sockets) |      | (Raw Bytes -> Cmd) |      |   DISPATCH    |  |
|  +--------------------+      +--------------------+      +---------------+  |
|                                                                  |          |
|                                                                  v          |
|  +-----------------------------------------------------------------------+  |
|  |                            STORAGE ENGINE                             |  |
|  |                                                                       |  |
|  |   +--------------------------+         +--------------------------+   |  |
|  |   |    Thread-Safe Cache     | <-----> |   Eviction Engine (LRU)  |   |  |
|  |   | (std::unordered_map +    |         |   (Tracks memory caps/   |   |  |
|  |   |  Synchronization Locks)  |         |    evicts old elements)  |   |  |
|  |   +--------------------------+         +--------------------------+   |  |
|  +-----------------------------------------------------------------------+  |
|                                  |                                          |
|                        (Asynchronous Logging)                               |
|                                  v                                          |
|  +-----------------------------------------------------------------------+  |
|  |                       PERSISTENCE LAYER (AOF)                         |  |
|  |             (Flushes operations safely to the disk drive)             |  |
|  +-----------------------------------------------------------------------+  |
+-----------------------------------------------------------------------------+

```

---

## 4. Advanced Terminology Glossary (For Your GitHub Readme)

### 1. I/O Multiplexing (`epoll`)

- **What it means:** Instead of spawning a completely separate operating system thread for every individual user connection (which wastes immense RAM and CPU overhead), we leverage a specialized kernel tracking system (`epoll` on Linux).

- **Why we use it:** It allows a single thread to observe thousands of network sockets at once. The operating system alerts our thread _only_ when a specific socket actually has incoming data ready to be handled, creating highly efficient networking.

### 2. Thread-Safety & Race Conditions

- **What it means:** A race condition occurs when multiple processor threads try to read and update the exact same memory address at the same time, leading to fatal data corruption.

- **Why we use it:** To make our system "thread-safe", we integrate specialized synchronization tools (like mutexes or locks) that force threads to take turns gracefully when executing state modifications.

### 3. Cache Eviction (LRU - Least Recently Used)

- **What it means:** Physical computer memory (RAM) is finite. An LRU policy acts as a smart memory manager that tracks which keys are being accessed least frequently.

- **Why we use it:** When our database hits its predefined threshold memory cap, the eviction system automatically purges the oldest, unlooked-at items to guarantee the server never crashes due to running out of RAM.

---
