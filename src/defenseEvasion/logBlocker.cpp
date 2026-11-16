// Wipre Event Viewer Logs
// want to use ClearEventLogA function from winbase.h
// Clear a specific Windows event log, saving a backup first.
// Use ClearEventLogA, declared in winbase.h through Windows.h.
#include <Windows.h>
#include <iostream>
#include <string>

#pragma comment(lib, "Advapi32.lib")
 int main(
  const char* logName= "Application";
  //backup file into a folder
  const char* backupPath = "C:\\EventLogBackups\\Application-before-clear.evt"
  

  std::cout
    << logName << "\n" << backupPath << "\n"
    << "Removes the curr records from sleected log \n"
    <<"Type 'CLEAR' to continue"


  /*
  Application
  C:\EventLogBackups\Application-before-clear.evt
  Removes the curr records from sleected log
  Type CLEAR to continue
  */

  
  
)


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
