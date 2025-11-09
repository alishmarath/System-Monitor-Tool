#include "system_info.h"
#include "process_info.h"
#include "utils.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>

// Main function for System Monitor Tool
int main() {
    char choice;
    int sortMode = 1; // 1=PID, 2=Name, 3=CPU, 4=Memory
    bool running = true;

    while (running) {
        clearScreen();
        SystemInfo sys = getSystemInfo();

        std::cout << "==================== SYSTEM MONITOR TOOL ====================\n";
        std::cout << "Uptime (hrs): " << sys.uptime << "\n";
        std::cout << "Total RAM (GB): " << sys.totalRAM
                  << " | Used: " << sys.usedRAM
                  << " | Free: " << sys.freeRAM << "\n";
        std::cout << "CPU Usage: " << sys.cpuUsage << "%\n";
        std::cout << "=============================================================\n";

        // Fetch running processes
        auto processes = getProcessList();

        // Sort processes based on user's choice
        if (sortMode == 2)
            std::sort(processes.begin(), processes.end(), [](auto& a, auto& b){ return a.name < b.name; });
        else if (sortMode == 3)
            std::sort(processes.begin(), processes.end(), [](auto& a, auto& b){ return a.cpuUsage > b.cpuUsage; });
        else if (sortMode == 4)
            std::sort(processes.begin(), processes.end(), [](auto& a, auto& b){ return a.memoryUsage > b.memoryUsage; });

        displayProcessList(processes, 15); // Display top 15 processes

        std::cout << "\nOptions:\n";
        std::cout << "  [K] Kill process  [S] Sort  [A] Auto-refresh  [R] Refresh  [Q] Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 'K' || choice == 'k') {
            int pid;
            std::cout << "Enter PID to kill: ";
            std::cin >> pid;
            killProcess(pid);
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
        else if (choice == 'S' || choice == 's') {
            std::cout << "Sort by: 1.PID  2.Name  3.CPU  4.Memory\nEnter: ";
            std::cin >> sortMode;
        }
        else if (choice == 'A' || choice == 'a') {
            std::cout << "Auto-refreshing every 3 seconds... Press Ctrl+C to stop.\n";
            while (true) {
                clearScreen();
                SystemInfo sysAuto = getSystemInfo();
                std::cout << "==================== SYSTEM MONITOR TOOL ====================\n";
                std::cout << "Uptime (hrs): " << sysAuto.uptime << "\n";
                std::cout << "Total RAM (GB): " << sysAuto.totalRAM
                          << " | Used: " << sysAuto.usedRAM
                          << " | Free: " << sysAuto.freeRAM << "\n";
                std::cout << "CPU Usage: " << sysAuto.cpuUsage << "%\n";
                std::cout << "=============================================================\n";

                auto procAuto = getProcessList();
                if (sortMode == 3)
                    std::sort(procAuto.begin(), procAuto.end(), [](auto& a, auto& b){ return a.cpuUsage > b.cpuUsage; });
                else if (sortMode == 4)
                    std::sort(procAuto.begin(), procAuto.end(), [](auto& a, auto& b){ return a.memoryUsage > b.memoryUsage; });

                displayProcessList(procAuto, 15);
                std::this_thread::sleep_for(std::chrono::seconds(3));
            }
        }
        else if (choice == 'R' || choice == 'r') {
            continue;
        }
        else if (choice == 'Q' || choice == 'q') {
            running = false;
        }
        else {
            std::cout << "❌ Invalid choice! Please try again.\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    std::cout << "Exiting System Monitor Tool.\n";
    return 0;
}
