#include "ThreadManager.h"
#include <windows.h>
#include <tlhelp32.h>

std::vector<ThreadInfo> ThreadManager::getThreadsForProcess(int pid)
{
    std::vector<ThreadInfo> threads;

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);

    THREADENTRY32 entry;
    entry.dwSize = sizeof(THREADENTRY32);

    if (Thread32First(snapshot, &entry))
    {
        do
        {
            if (entry.th32OwnerProcessID == pid)
            {
                ThreadInfo t;
                t.threadID = entry.th32ThreadID;
                t.priority = entry.tpBasePri;

                threads.push_back(t);
            }

        } while (Thread32Next(snapshot, &entry));
    }

    CloseHandle(snapshot);

    return threads;
}