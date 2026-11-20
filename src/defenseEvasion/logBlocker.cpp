// Wipre Event Viewer Logs
// want to use ClearEventLogA function from winbase.h
// Clear a specific Windows event log, saving a backup first.
// Use ClearEventLogA, declared in winbase.h through Windows.h.
#include <Windows.h>
#include <iostream>
#include <string>

#pragma comment(lib, "wevtapi.lib") //for windows function

int main() {
    LPCWSTR logName1 = "Application";
    LPCWSTR logName2 = "System";
    LPCWSTR logName3 = "Security";
    LPCWSTR backupPath1 =
        "C:\\EventLogBackups\\Application_b4_clear.evt";
    LPCWSTR backupPath2 =
        "C:\\EventLogBackups\\System_b4_clear.evt";
    LPCWSTR backupPath3 =
        "C:\\EventLogBackups\\Secuirty_b4_clear.evt";

    std::cout
        << "Log: " << logName << "\n"
        << "Backup: " << backupPath << "\n"
        << "This will remove the curr records from the selected log.\n"
        << "Type CLEAR to continue: ";
    

    std::string confirmation; //stores response here
    std::getline(std::cin, confirmation);

    //if cleared NOT successfully
    if (confirmation != "CLEAR") {
        std::cout << "Cancelled. No changes made.\n";
        return 0;
    }
    
    if (EvtClearLog(NULL, logName1, backupPath, 0)) {
        std::wcout << L"Successfully cleared the " << logName1 << L"log."<< std::endl;
    } else {
        std::wcerr << L"Failed to clear log " << logName1 << L"." << std::endl;
    }
    if (EvtClearLog(NULL, logName2, backupPath, 0)) {
        std::wcout << L"Successfully cleared the " << logName2 << L"log."<< std::endl;
    } else {
        std::wcerr << L"Failed to clear log " << logName2 << L"." << std::endl;
    }
    if (EvtClearLog(NULL, logName3, backupPath, 0)) {
        std::wcout << L"Successfully cleared the " << logName3 << L"log."<< std::endl;
    } else {
        std::wcerr << L"Failed to clear log " << logName3 << L"." << std::endl;
    }

    
    return 0;
}



/* \\BOOL ClearEventLogA(
  [in] HANDLE hEventLog,
  [in] LPCSTR lpBackupFileName
);

[in] hEventLog

A handle to the event log to be cleared. The OpenEventLog function returns this handle.

[in] lpBackupFileName

The absolute or relative path of the backup file. If this file already exists, the function fails.

If the lpBackupFileName parameter is NULL, the event log is not backed up.

return value is nonzero if success, otherwise zero

Needs at least Windows 2000 Professional/Server, include Windows.h, in Advapi32.lib, Advapi32.dll

Detection to prevent event log clearing includes ElfClearEventLogFileW, OpenEventLogA, ElfClearEventLogFile, OpenEventLog

*/
