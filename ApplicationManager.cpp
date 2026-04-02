#include "ApplicationManager.h"
#include <windows.h>
#include <map>
#include <string>

std::map<int, std::string> applications;

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam)
{
    if (!IsWindowVisible(hwnd))
        return TRUE;

    char title[256];
    GetWindowTextA(hwnd, title, sizeof(title));

    if (strlen(title) == 0)
        return TRUE;

    DWORD pid;
    GetWindowThreadProcessId(hwnd, &pid);

    applications[pid] = title;

    return TRUE;
}

std::map<int, std::string> ApplicationManager::getRunningApplications()
{
    applications.clear();
    EnumWindows(EnumWindowsProc, 0);
    return applications;
}