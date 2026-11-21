#include <Windows.h>
#include <winevt.h>
#include <iostream>
#include <string>

#pragma comment(lib, "wevtapi.lib") //for windows function

int main() {
    LPCWSTR logName1 = L"Application";
    LPCWSTR logName2 = L"System";
    LPCWSTR logName3 = L"Security";

    LPCWSTR backupPath1 =
        L"C:\\EventLogBackups\\Application_b4_clear.evtx";
    LPCWSTR backupPath2 =
        L"C:\\EventLogBackups\\System_b4_clear.evtx";
    LPCWSTR backupPath3 =
        L"C:\\EventLogBackups\\Security_b4_clear.evtx";

    std::wcout
        << L"Logs: " << logName1 << L", "
        << logName2 << L", " << logName3 << L"\n"
        << L"Backups:\n"
        << backupPath1 << L"\n"
        << backupPath2 << L"\n"
        << backupPath3 << L"\n"
        << L"This will remove the curr records from the selected logs.\n"
        << L"Type CLEAR to continue: ";

    std::wstring confirmation; //stores response here
    std::getline(std::wcin, confirmation);

    //if cleared NOT successfully
    if (confirmation != L"CLEAR") {
        std::wcout << L"Cancelled. No changes made.\n";
        return 0;
    }

    if (EvtClearLog(NULL, logName1, backupPath1, 0)) {
        std::wcout << L"Successfully cleared the "
                   << logName1 << L" log." << std::endl;
    } else {
        std::wcerr << L"Failed to clear log "
                   << logName1 << L"." << std::endl;
    }

    if (EvtClearLog(NULL, logName2, backupPath2, 0)) {
        std::wcout << L"Successfully cleared the "
                   << logName2 << L" log." << std::endl;
    } else {
        std::wcerr << L"Failed to clear log "
                   << logName2 << L"." << std::endl;
    }

    if (EvtClearLog(NULL, logName3, backupPath3, 0)) {
        std::wcout << L"Successfully cleared the "
                   << logName3 << L" log." << std::endl;
    } else {
        std::wcerr << L"Failed to clear log "
                   << logName3 << L"." << std::endl;
    }

    return 0;
}

// fyi this script will generate event IDs 104 and 1102. might want to turn off the windows event log