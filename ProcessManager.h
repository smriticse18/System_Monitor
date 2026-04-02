#pragma once
#include "Models.h"
#include <vector>

class ProcessManager
{
public:
    std::vector<ProcessInfo> getProcesses();
};