// Wipre Event Viewer Logs
// want to use ClearEventLogA function from winbase.h

/* BOOL ClearEventLogA(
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
