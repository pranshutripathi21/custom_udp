#include <winsock2.h>
#include <iostream>
#include <fstream>

#pragma comment(lib, "ws2_32.lib")

#define PORT 9090
#define BUFFER 1024

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSock, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSock, 1);

    cout << "TCP Server Running...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    ofstream out("received_tcp.txt", ios::binary);

    char buffer[BUFFER];
    int bytes;

    while ((bytes = recv(clientSock, buffer, BUFFER, 0)) > 0)
        out.write(buffer, bytes);

    cout << "TCP Transfer Complete\n";

    out.close();
    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
}