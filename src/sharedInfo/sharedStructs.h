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