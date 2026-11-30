#pragma once
// Correct order
#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>

constexpr int DEFAULT_PORT = 27015;

bool initWinsock();
SOCKET createListenSocket(int port);
void runServer(SOCKET listenSocket);
void cleanupWinsock(SOCKET listenSocket);