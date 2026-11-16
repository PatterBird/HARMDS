// Wipre Event Viewer Logs
// want to use ClearEventLogA function from winbase.h
// Clear a specific Windows event log, saving a backup first.
// Use ClearEventLogA, declared in winbase.h through Windows.h.
#include <Windows.h>
#include <iostream>
#include <string>

#pragma comment(lib, "Advapi32.lib") //for windows function

int main() {
    const char* logName = "Application";
    const char* backupPath =
        "C:\\EventLogBackups\\Application-before-clear.evt";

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

    std::cout << "Confirmation received. No log operation implemented yet.\n";

    // TODO: Open the selected log.
    // TODO: Perform the operation with the backup path.
    // TODO: Report success or failure and release the handle.

    return 0;
}



//instructions from team lead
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
