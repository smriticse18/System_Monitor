#include "UI.h"
#include <iostream>
#include <iomanip>

void UI::display(std::vector<ProcessInfo>& processes)
{
    std::cout << "PID      Name                     Threads     RAM(MB)\n";
    std::cout << "----------------------------------------------------------\n";

    for (auto& p : processes)
    {
        std::cout << std::setw(8) << p.pid
                  << std::setw(25) << p.name
                  << std::setw(10) << p.threadCount
                  << std::setw(10) << p.memoryUsage / (1024 * 1024)
                  << "\n";
    }
}