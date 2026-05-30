#include <iostream>
#include <sstream>
#include <fstream>

#include <winsock2.h>

int main() {
    WSADATA wsaData;
    WORD versionRequired = MAKEWORD(2, 2);
    if (WSAStartup(versionRequired, &wsaData) != NO_ERROR) {
        std::cerr << "Winsock dll not found\n";
        return -1;
    }

    auto serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Could not create listening socket\n";
        WSACleanup();
        return -1;
    }

    int port = 80;
    sockaddr_in address;
    address.sin_family      = AF_INET;
    address.sin_port        = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) ==
        SOCKET_ERROR) {
        std::cerr << "Could not bind listening socket\n";
        WSACleanup();
        return -1;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Could not listen on socket\n";
        WSACleanup();
        return -1;
    }

    std::cout << "HTTP server started on port 80\n";

    sockaddr_in clientAddress;
    auto clientSocket = accept(serverSocket, reinterpret_cast<sockaddr*>(&clientAddress), nullptr);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Could not accept connection\n";
        WSACleanup();
        return -1;
    }

    char buffer[1024]{};
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        std::cout << "Recieved requrest (" << bytesReceived << " bytes):\n";
        std::cout << buffer << '\n';
    }

    std::stringstream ss;
    ss << buffer;

    std::string method{};
    std::string path{};
    std::string version{};
    std::string temp{};
    ss >> method >> path >> version;

    std::cout << method << ' ' << path << ' ' << version << '\n';

    std::ifstream in("../" + path);
    std::string content{};
    std::stringstream fileBuf;
    fileBuf << in.rdbuf();
    content = fileBuf.str();

    std::stringstream response;
    response << "HTTP/1.1 200 OK\r\n"
        << "Content-Type: text/html\r\n"
        << "Content-Length: " << content.length() << "\r\n"
        << "Connection: close\r\n"
        << "\r\n"
        << content;

    send(clientSocket, response.str().c_str(), response.str().length(), 0);

    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}