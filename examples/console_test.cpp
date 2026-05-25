#include <iostream>
#include <memory>
#include <ossim/simulator.hpp>

using namespace ossim;

int main() {
    std::cout << "===========================================\n";
    std::cout << "  Operating System Simulator Console Test  \n";
    std::cout << "===========================================\n\n";

    Simulator sim;
    
    // Set up a kernel:
    // Scheduler: RoundRobin
    // Quantum: 3
    // Overload: 1
    // Memory Manager: LRU
    // Page shift delay: 1
    // Virtual Pages: 10
    // RAM Pages: 4
    sim.set_kernel(SchedulerKind::RoundRobin, 3, 1, MemoryManagerKind::LRU, 1, 10, 4);

    // Push some processes:
    // born_time, exec_time, deadline, pid, nPages
    std::cout << "Pushing processes:\n";
    std::cout << " - Process 1: Born=0, Exec=4, Deadline=10, Pages=2\n";
    std::cout << " - Process 2: Born=2, Exec=3, Deadline=5,  Pages=3\n";
    std::cout << " - Process 3: Born=4, Exec=2, Deadline=8,  Pages=2\n\n";
    
    sim.push(0, 4, 10, 1, 2);
    sim.push(2, 3, 5,  2, 3);
    sim.push(4, 2, 8,  3, 2);

    std::cout << "Starting Simulation...\n";
    std::cout << "-------------------------------------------\n";

    while (sim.remaining_processes() > 0 || sim.cpu_state() != CPUState::Idle) {
        sim.run();

        unsigned time = sim.cpu_time();
        CPUState state = sim.cpu_state();
        unsigned pid = sim.cpu_pid();
        
        std::cout << "Time: " << time << " | CPU State: ";
        switch (state) {
            case CPUState::Idle:
                std::cout << "IDLE";
                break;
            case CPUState::Exec:
                std::cout << "EXEC (P" << pid << ")";
                if (sim.is_over_deadline()) {
                    std::cout << " [OVER DEADLINE!]";
                }
                break;
            case CPUState::Overload:
                std::cout << "OVERLOAD (Kernel)";
                break;
        }

        // Print RAM state
        auto &mem = sim.get_memory_manager();
        std::cout << " | RAM: [";
        for (size_t i = 0; i < mem.ram.size(); ++i) {
            if (mem.ram[i].first == 0) {
                std::cout << "-";
            } else {
                std::cout << "P" << mem.ram[i].first << ":" << mem.ram[i].second;
            }
            if (i < mem.ram.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";

        sim.time();
    }

    std::cout << "-------------------------------------------\n";
    std::cout << "Simulation completed!\n";
    std::cout << "Average Turnaround Time: " << sim.runtime_per_process() << "\n";
    std::cout << "===========================================\n";

    return 0;
}
