#include "SystemInfo.h"
#include <windows.h>
#include <iostream>

void SystemInfo::printMemoryInfo()
{
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);

    GlobalMemoryStatusEx(&mem);

    std::cout << "Total RAM: "
              << mem.ullTotalPhys / (1024 * 1024)
              << " MB\n";

    std::cout << "Available RAM: "
              << mem.ullAvailPhys / (1024 * 1024)
              << " MB\n\n";
}