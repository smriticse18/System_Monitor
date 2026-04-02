#include <iostream>
#include <windows.h>

#include "ProcessManager.h"
#include "ThreadManager.h"
#include "MemoryManager.h"
#include "ApplicationManager.h"
#include "SystemInfo.h"
#include "Logger.h"
#include "UI.h"

int main()
{
    ProcessManager processManager;
    ThreadManager threadManager;
    MemoryManager memoryManager;
    ApplicationManager appManager;
    SystemInfo systemInfo;
    Logger logger;
    UI ui;

    while (true)
    {
        system("cls");

        systemInfo.printMemoryInfo();

        auto processes = processManager.getProcesses();
        auto apps = appManager.getRunningApplications();

        for (auto& p : processes)
        {
            p.memoryUsage = memoryManager.getProcessMemory(p.pid);
            p.threads = threadManager.getThreadsForProcess(p.pid);

            if (apps.find(p.pid) != apps.end())
            {
                p.isApplication = true;
                p.windowTitle = apps[p.pid];
            }
        }

        ui.display(processes);

        logger.saveLog(processes);

        Sleep(5000);
    }

    return 0;
}