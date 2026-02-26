#include <winsock2.h>
#include <iostream>
#include <map>
#include <fstream>
#include <ctime>
#include "../shared/packet.h"

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define WINDOW_SIZE 5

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

    ofstream out("received_sr.txt", ios::binary);

    map<int, Packet> buffer;
    int base = 0;

    srand(time(0));

    cout << "SR Server Running...\n";

    while (true) {
        Packet pkt{};
        int len = sizeof(clientAddr);

        int bytes = recvfrom(sock, (char*)&pkt, sizeof(pkt), 0,
                             (sockaddr*)&clientAddr, &len);

        if (bytes <= 0) continue;

        // Simulate 20% packet drop
        if (rand() % 10 < 2) {
            cout << "Simulated drop: " << pkt.seq << endl;
            continue;
        }

        if (pkt.type == DATA) {
            cout << "Received: " << pkt.seq << endl;

            Packet ack{};
            ack.type = ACK;
            ack.seq = pkt.seq;

            sendto(sock, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&clientAddr, len);

            if (pkt.seq >= base && pkt.seq < base + WINDOW_SIZE)
                buffer[pkt.seq] = pkt;

            while (buffer.count(base)) {
                out.write(buffer[base].data, buffer[base].length);
                buffer.erase(base);
                base++;
            }
        }

        if (pkt.type == END) {
            cout << "SR Transfer Complete\n";
            break;
        }
    }

    out.close();
    closesocket(sock);
    WSACleanup();
}