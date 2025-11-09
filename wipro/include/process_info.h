#ifndef PROCESS_INFO_H
#define PROCESS_INFO_H

#include <string>
#include <vector>

struct ProcessInfo {
    int pid;
    std::string name;
    double cpuUsage;
    double memoryUsage;
};

std::vector<ProcessInfo> getProcessList();
void displayProcessList(const std::vector<ProcessInfo>& processes, int limit = 15);
bool killProcess(int pid);

#endif
