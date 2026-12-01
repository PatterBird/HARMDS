#pragma once
#include <string>

// Function to send messages
void sendTCP(const std::wstring& ip, int port, const std::wstring& msg);