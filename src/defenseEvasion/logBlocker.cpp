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

// fyi this script will generate event IDs 104 and 1102. might want to turn off the windows event log
