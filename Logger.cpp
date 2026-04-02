#include "Logger.h"
#include <fstream>
#include <iomanip>
#include <ctime>
#include <direct.h>

void Logger::saveLog(std::vector<ProcessInfo>& processes)
{
    _mkdir("logs");

    std::ofstream file("logs/system_log.txt", std::ios::app);

    if (!file.is_open())
        return;

    // Timestamp
    time_t now = time(0);
    tm *ltm = localtime(&now);

    file << "\n=====================================================\n";
    file << "SYSTEM MONITOR LOG\n";
    file << "Timestamp: "
         << 1900 + ltm->tm_year << "-"
         << 1 + ltm->tm_mon << "-"
         << ltm->tm_mday << " "
         << ltm->tm_hour << ":"
         << ltm->tm_min << ":"
         << ltm->tm_sec << "\n";
    file << "=====================================================\n\n";

    file << "PROCESS SUMMARY\n";
    file << "-----------------------------------------------------\n";

    file << std::left
         << std::setw(8) << "PID"
         << std::setw(25) << "Process"
         << std::setw(10) << "Threads"
         << std::setw(10) << "RAM(MB)"
         << "\n";

    file << "-----------------------------------------------------\n";

    for (auto &p : processes)
    {
        file << std::setw(8) << p.pid
             << std::setw(25) << p.name
             << std::setw(10) << p.threadCount
             << std::setw(10) << p.memoryUsage / (1024 * 1024)
             << "\n";
    }

    file << "\nTHREAD DETAILS\n";
    file << "-----------------------------------------------------\n";

    for (auto &p : processes)
    {
        if (p.threads.empty())
            continue;

        file << "\nProcess: " << p.name
             << " (PID " << p.pid << ")\n";

        file << std::setw(15) << "ThreadID"
             << std::setw(10) << "Priority"
             << "\n";

        for (auto &t : p.threads)
        {
            file << std::setw(15) << t.threadID
                 << std::setw(10) << t.priority
                 << "\n";
        }
    }

    file << "\n-----------------------------------------------------\n";
    file << "END OF SNAPSHOT\n";
    file << "=====================================================\n";

    file.close();
}