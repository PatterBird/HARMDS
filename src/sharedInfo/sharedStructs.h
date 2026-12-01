#pragma once
#include <Windows.h>
#include <string>
#include <vector>

struct WifiResult {
    std::wstring ssid;
    std::wstring profileName;
    FILETIME timestamp;
};

void saveWifi(const WifiResult& result);
std::vector<WifiResult> getWifiHistory();

// Set IP and port here
inline std::wstring internetAddress = L"127.0.0.1";
inline int portNumber = 4444;