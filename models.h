#pragma once
#include <string>
#include <vector>

struct ThreadInfo
{
    int threadID;
    int priority;
};

struct ProcessInfo
{
    int pid;
    int parentPID;
    std::string name;

    int threadCount;
    size_t memoryUsage;

    bool isApplication = false;
    std::string windowTitle;

    std::vector<ThreadInfo> threads;
};