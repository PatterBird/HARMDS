#pragma once
#ifndef PERSIST_H
#define PERSIST_H

#include <windows.h>
#include <string>

class persistence {
private:
    HKEY         root_key;
    std::wstring subKey_path;
    std::wstring secondary_path;
    HKEY         activeHandle = nullptr;

public:
    // Constructor & Destructor
    persistence(HKEY root, const std::wstring& path);
    ~persistence();

    // Registry - needs an open handle, so instance methods
    bool keyExists();
    bool createKeyIfMissing();
    bool setStringValue(const std::wstring& valueName, const std::wstring& data);
    bool ensurePersistence(const std::wstring& valueName, const std::wstring& expectedData);

    // File system - static because they dont need root_key or activeHandle
    static bool pathExists(const std::wstring& filePath);
    static bool createDirectoryIfMissing(const std::wstring& dirPath);
    static bool copyToBackup(const std::wstring& sourcePath, const std::wstring& backupDir);

    // Watchdog (this is like theeee schdudlued task)
    static bool registerWatchdogTask(const std::wstring& primaryPath,
        const std::wstring& backupPath);

    // User management THAT DOESNT EVEN WORK. this was extra anwasy so maybe i'll do it over thnasggving breka or smth
    static bool createUserAccount(const std::wstring& username,
        const std::wstring& password);
    static bool copyAppToUserHome(const std::wstring& username,
        const std::wstring& appPath);
    static bool grantRegistryAccess(HKEY root,
        const std::wstring& subKeyPath,
        const std::wstring& username);
};

#endif // PERSIST_H