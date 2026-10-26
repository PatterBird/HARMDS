#include "./sharedStructs.h"
#include <mutex>

static std::vector<WifiResult> wifiHistory; 
static std::mutex wifiMutex;

// SSID info is stored here
void saveWifi(const WifiResult& result) {
    std::lock_guard<std::mutex> lock(wifiMutex);
    wifiHistory.push_back(result);
}

// Get the SSID info saved
std::vector<WifiResult> getWifiHistory() {
    std::lock_guard<std::mutex> lock(wifiMutex);
    return wifiHistory;
}
