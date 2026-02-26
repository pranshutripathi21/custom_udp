#pragma once
#include <cstring>

#define DATA 1
#define ACK  2
#define END  3

#define MAX_PAYLOAD 1024

struct Packet {
    int type;
    int seq;
    int length;
    char data[MAX_PAYLOAD];

    Packet() {
        type = 0;
        seq = 0;
        length = 0;
        memset(data, 0, MAX_PAYLOAD);
    }
};