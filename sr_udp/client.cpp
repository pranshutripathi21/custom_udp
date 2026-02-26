#include <winsock2.h>
#include <iostream>
#include<cmath>
#include <map>
#include <fstream>
#include <chrono>
#include <thread>
#include "../shared/packet.h"

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define WINDOW_SIZE 5

using namespace std;
using namespace chrono;

struct WindowPacket {
    Packet pkt;
    bool acked;
    steady_clock::time_point sendTime;
};

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    ifstream in("input.txt", ios::binary);

    map<int, WindowPacket> window;

    int base = 0;
    int nextSeq = 0;
    bool eof = false;

    double EstimatedRTT = 500;
    double DevRTT = 0;
    double TimeoutInterval = 500;

    int totalSent = 0;
    int retransmissions = 0;

    auto startTime = steady_clock::now();

    cout << "Starting SR transfer...\n";

    while (!eof || !window.empty()) {

        while (!eof && nextSeq < base + WINDOW_SIZE) {
            Packet pkt{};
            pkt.type = DATA;
            pkt.seq = nextSeq;

            in.read(pkt.data, MAX_PAYLOAD);
            pkt.length = in.gcount();

            if (pkt.length <= 0) {
                eof = true;
                break;
            }

            sendto(sock, (char*)&pkt, sizeof(pkt), 0,
                   (sockaddr*)&serverAddr, sizeof(serverAddr));

            totalSent++;
            cout << "Sent: " << pkt.seq << endl;

            WindowPacket wp;
            wp.pkt = pkt;
            wp.acked = false;
            wp.sendTime = steady_clock::now();

            window[nextSeq] = wp;
            nextSeq++;
        }

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        timeval tv{};
        tv.tv_sec = 0;
        tv.tv_usec = 100000;

        if (select(0, &readfds, NULL, NULL, &tv) > 0) {
            Packet ack{};
            recvfrom(sock, (char*)&ack, sizeof(ack), 0, NULL, NULL);

            if (ack.type == ACK && window.count(ack.seq)) {
                auto now = steady_clock::now();
                auto sample = duration_cast<milliseconds>(
                    now - window[ack.seq].sendTime).count();

                
                EstimatedRTT = 0.875 * EstimatedRTT + 0.125 * sample;
                DevRTT = 0.75 * DevRTT + 0.25 * abs(sample - EstimatedRTT);
                TimeoutInterval = EstimatedRTT + 4 * DevRTT;

                window[ack.seq].acked = true;

                cout << "ACK: " << ack.seq
                     << " | Timeout: " << TimeoutInterval << "ms\n";
            }
        }

        auto now = steady_clock::now();

        for (auto &entry : window) {
            if (!entry.second.acked) {
                auto elapsed = duration_cast<milliseconds>(
                    now - entry.second.sendTime).count();

                if (elapsed > TimeoutInterval) {
                    sendto(sock, (char*)&entry.second.pkt,
                           sizeof(Packet), 0,
                           (sockaddr*)&serverAddr,
                           sizeof(serverAddr));

                    entry.second.sendTime = steady_clock::now();
                    retransmissions++;
                    totalSent++;
                    cout << "Retransmit: " << entry.first << endl;
                }
            }
        }

        while (window.count(base) && window[base].acked) {
            window.erase(base);
            base++;
        }
    }

    Packet endPkt{};
    endPkt.type = END;
    sendto(sock, (char*)&endPkt, sizeof(endPkt), 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    auto endTime = steady_clock::now();
    double durationSec =
        duration_cast<milliseconds>(endTime - startTime).count() / 1000.0;

    double throughput = (nextSeq * MAX_PAYLOAD) /
                        durationSec / 1024;

    cout << "\n=== SR Stats ===\n";
    cout << "Time: " << durationSec << " sec\n";
    cout << "Total packets: " << totalSent << endl;
    cout << "Retransmissions: " << retransmissions << endl;
    cout << "Throughput: " << throughput << " KB/s\n";

    in.close();
    closesocket(sock);
    WSACleanup();
}