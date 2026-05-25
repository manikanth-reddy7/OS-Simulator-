# OS Simulator (OSSim)

A modular, lightweight C++17 library for simulating CPU scheduling and virtual memory management.

This project simulates operating system core components, including CPU execution states, scheduling queues, virtual-to-physical page table mapping, page faults, and disk swapping.

---

## Features

*   **CPU Schedulers**:
    *   **FIFO** (First-In, First-Out)
    *   **SJF** (Shortest Job First)
    *   **Round Robin** (Preemptive with context switch overload delay)
    *   **EDF** (Earliest Deadline First)
*   **Memory Managers**:
    *   **FIFO** (First-In, First-Out page replacement)
    *   **LRU** (Least Recently Used page replacement)
*   **Architecture**:
    *   Clean object-oriented architecture in C++17.
    *   Easily extensible base classes for custom scheduling or memory management logic.
    *   Supports both console and GUI (Qt) interfaces.

---

## Building & Installing

### Compile the Library
```bash
./configure
make
```

### Install
```bash
make install
```

---

## Running the Console Demo

A simple terminal-based simulation runner is included in the project:

1. Compile the console runner:
   ```bash
   g++ -std=c++17 -I include examples/console_test.cpp libossim.a -o console_test.exe
   ```
2. Run the simulation:
   ```bash
   ./console_test.exe
   ```
## OUTPUT
<img width="754" height="647" alt="Screenshot 2026-05-25 120241" src="https://github.com/user-attachments/assets/24a6429d-296c-4b7d-874a-8215557dce8c" />
