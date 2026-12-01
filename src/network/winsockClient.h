#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <mutex>

#pragma comment(lib, "Ws2_32.lib")

bool InitializeWinsockClient(std::wstring ip, int port);
bool SendWinsockData(const std::string& data);
void CloseWinsockClient();