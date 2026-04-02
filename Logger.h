#pragma once
#include "Models.h"
#include <vector>

class Logger
{
public:
    void saveLog(std::vector<ProcessInfo>& processes);
};