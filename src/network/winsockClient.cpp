#include "winsockClient.h"


// Ensure local to files
namespace {
    SOCKET clientSocket = INVALID_SOCKET;
    bool wsaInitialized = false;
    std::mutex socketSendMutex;

    void CloseSocketOnly() {
        if (clientSocket != INVALID_SOCKET) {
            closesocket(clientSocket);
            clientSocket = INVALID_SOCKET;
        }
    }
} // end namespace


bool InitializeWinsockClient(std::wstring targetIp, int targetPort) {
    CloseSocketOnly();

    WSADATA wsaData;
    if (!wsaInitialized) {
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            return false;
        }
        wsaInitialized = true;
    }

    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(static_cast<u_short>(targetPort));
    if (InetPtonW(AF_INET, targetIp.c_str(), &serverAddr.sin_addr) != 1) {
        CloseSocketOnly();
        return false;
    }

    if (connect(clientSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR) {
        CloseSocketOnly();
        return false;
    }

    return true;
}

bool SendWinsockData(const std::string& data) {
    if (clientSocket == INVALID_SOCKET) {
        return false;
    }
    if (data.empty()) {
        return true;
    }

    std::lock_guard<std::mutex> lock(socketSendMutex);

    size_t totalSent = 0;
    while (totalSent < data.size()) {
        int remaining = static_cast<int>(data.size() - totalSent);
        int sent = send(clientSocket, data.data() + totalSent, remaining, 0);
        if (sent == SOCKET_ERROR || sent == 0) {
            return false;
        }
        totalSent += static_cast<size_t>(sent);
    }

    return true;
}


// Clean up
void CloseWinsockClient() {
    CloseSocketOnly();
    if (wsaInitialized) {
        WSACleanup();
        wsaInitialized = false;
    }
}
