# Custom Reliable Transport Protocol over UDP

## Overview
This project implements a user-space reliable transport protocol over UDP using Selective Repeat ARQ. It demonstrates core transport-layer networking concepts including sliding window flow control, sequence number management, retransmissions, and RTT-based adaptive timeout.

The implementation is benchmarked against:
- Standard TCP
- Raw UDP

## Features
- Selective Repeat ARQ
- Sliding Window Protocol
- Sequence Number Validation
- Adaptive Timeout (RTT Estimation)
- Packet Loss Simulation
- Throughput & Latency Benchmarking

## Tech Stack
- C++
- Winsock (Windows Sockets API)
- Socket Programming
- Computer Networks (Transport Layer Concepts)

## Motivation
To understand and re-implement reliability mechanisms similar to TCP at the application layer over UDP, and analyze performance tradeoffs under different network conditions.

## How to Run
Compile using:
g++ client.cpp -o client.exe -lws2_32
g++ server.cpp -o server.exe -lws2_32

Run server first, then client.