#include "winsockServer.h"
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib")

bool initWinsock() {
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        printf("WSAStartup failed: %d\n", iResult);
        return false;
    }
    return true;
}

SOCKET createListenSocket(int port) {
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        return INVALID_SOCKET;
    }

    sockaddr_in serverAddr = {};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(static_cast<u_short>(port));
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    int iResult = bind(
        serverSocket,
        reinterpret_cast<sockaddr*>(&serverAddr),
        sizeof(serverAddr)
    );
    if (iResult == SOCKET_ERROR) {
        printf("Bind failed: %d\n", WSAGetLastError());
        closesocket(serverSocket);
        return INVALID_SOCKET;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        printf("Listen failed: %d\n", WSAGetLastError());
        closesocket(serverSocket);
        return INVALID_SOCKET;
    }

    printf("Server listening on port %d...\n", port);
    return serverSocket;
}

void runServer(SOCKET listenSocket) {
    while (true) {
        SOCKET clientSocket = accept(listenSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            printf("Accept failed: %d\n", WSAGetLastError());
            break;
        }

        printf("Client connected!\n");

        char recvBuffer[512];
        int bytesReceived;

        while ((bytesReceived = recv(
            clientSocket,
            recvBuffer,
            sizeof(recvBuffer),
            0
        )) > 0) {
            printf("Received %d bytes: ", bytesReceived);
            fwrite(recvBuffer, 1, bytesReceived, stdout);
            printf("\n");
        }

        if (bytesReceived == SOCKET_ERROR) {
            printf("Receive failed: %d\n", WSAGetLastError());
        }
        else {
            printf("Client disconnected.\n");
        }

        closesocket(clientSocket);
    }
}

void cleanupWinsock(SOCKET listenSocket) {
    if (listenSocket != INVALID_SOCKET) {
        closesocket(listenSocket);
    }
    WSACleanup();
}

int main() {
    if (!initWinsock()) {
        return 1;
    }

    SOCKET serverSocket = createListenSocket(DEFAULT_PORT);
    if (serverSocket == INVALID_SOCKET) {
        cleanupWinsock(INVALID_SOCKET);
        return 1;
    }

    runServer(serverSocket);
    cleanupWinsock(serverSocket);
    return 0;
}