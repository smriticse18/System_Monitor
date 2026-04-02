#include "MemoryManager.h"
#include <windows.h>
#include <psapi.h>

size_t MemoryManager::getProcessMemory(int pid)
{
    HANDLE process = OpenProcess(
        PROCESS_QUERY_INFORMATION | PROCESS_VM_READ,
        FALSE,
        pid);

    PROCESS_MEMORY_COUNTERS pmc;

    if (process)
    {
        if (GetProcessMemoryInfo(process, &pmc, sizeof(pmc)))
        {
            CloseHandle(process);
            return pmc.WorkingSetSize;
        }
    }

    return 0;
}