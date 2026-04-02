#pragma once
#include <map>
#include <string>

class ApplicationManager
{
public:
    std::map<int, std::string> getRunningApplications();
};