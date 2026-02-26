#include <winsock2.h>
#include <iostream>
#include <fstream>
#include <chrono>

#pragma comment(lib, "ws2_32.lib")

#define PORT 10000
#define BUFFER 1024

using namespace std;
using namespace chrono;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    ifstream in("input.txt", ios::binary);
    char buffer[BUFFER];

    long long totalBytes = 0;
    int totalPackets = 0;

    auto start = steady_clock::now();

    while (in.read(buffer, BUFFER) || in.gcount() > 0) {
        int bytes = in.gcount();

        sendto(sock, buffer, bytes, 0,
               (sockaddr*)&serverAddr,
               sizeof(serverAddr));

        totalBytes += bytes;
        totalPackets++;
    }

    auto end = steady_clock::now();

    double duration =
        duration_cast<milliseconds>(end - start).count() / 1000.0;

    double throughput =
        (totalBytes / 1024.0) / duration;

    cout << "\n=== Raw UDP Stats ===\n";
    cout << "Time: " << duration << " sec\n";
    cout << "Total bytes: " << totalBytes << endl;
    cout << "Packets sent: " << totalPackets << endl;
    cout << "Throughput: " << throughput << " KB/s\n";

    in.close();
    closesocket(sock);
    WSACleanup();
}