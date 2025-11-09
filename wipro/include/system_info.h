#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H

#include <string>

struct SystemInfo {
    double uptime;
    double totalRAM;
    double freeRAM;
    double usedRAM;
    double cpuUsage;
};

SystemInfo getSystemInfo();

#endif
