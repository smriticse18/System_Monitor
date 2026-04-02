#include "ProcessManager.h"
#include <windows.h>
#include <tlhelp32.h>

std::vector<ProcessInfo> ProcessManager::getProcesses()
{
    std::vector<ProcessInfo> processes;

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(snapshot, &entry))
    {
        do
        {
            ProcessInfo p;

            p.pid = entry.th32ProcessID;
            p.parentPID = entry.th32ParentProcessID;
            p.name = entry.szExeFile;
            p.threadCount = entry.cntThreads;

            processes.push_back(p);

        } while (Process32Next(snapshot, &entry));
    }

    CloseHandle(snapshot);

    return processes;
}