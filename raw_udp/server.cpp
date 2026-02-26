#include <winsock2.h>
#include <iostream>
#include <fstream>

#pragma comment(lib, "ws2_32.lib")

#define PORT 10000
#define BUFFER 1024

using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{}, clientAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&serverAddr, sizeof(serverAddr));

    ofstream out("received_raw.txt", ios::binary);

    char buffer[BUFFER];
    int len = sizeof(clientAddr);

    cout << "Raw UDP Server Running...\n";

    while (true) {
        int bytes = recvfrom(sock, buffer, BUFFER, 0,
                             (sockaddr*)&clientAddr, &len);
        if (bytes <= 0) break;
        out.write(buffer, bytes);
    }

    out.close();
    closesocket(sock);
    WSACleanup();
}