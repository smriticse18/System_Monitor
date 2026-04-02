#pragma once
#include "Models.h"
#include <vector>

class ThreadManager
{
public:
    std::vector<ThreadInfo> getThreadsForProcess(int pid);
};