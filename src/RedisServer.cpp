#include "../include/RedisServer.h"
#include <iostream>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")  // Link Winsock library
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

static RedisServer* global_server = nullptr;

RedisServer::RedisServer(int port) : port(port), server_socket(-1), running(true) {
    global_server = this;
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        // Handle error (e.g., exit or throw)
    }
#endif
}

void RedisServer::run() {
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        std::cerr << "Failed to create socket." << std::endl;
        return;
    }

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(server_socket, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Bind failed." << std::endl;
#ifdef _WIN32
        closesocket(server_socket);
#else
        close(server_socket);
#endif
        return;
    }

    std::cout << "Server bound to port " << port << std::endl;
}

void RedisServer::shutdown() {
    running = false;
    if (server_socket != -1) {
#ifdef _WIN32
        closesocket(server_socket);
#else
        close(server_socket);
#endif
    }
#ifdef _WIN32
    WSACleanup();
#endif
    std::cout << "Server shutdown initiated." << std::endl;
}