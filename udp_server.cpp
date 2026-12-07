/*
 * Program 16 (Server): Simple UDP File Transfer Server
 * Compile & Run: g++ -std=c++17 udp_server.cpp -o udp_server && ./udp_server
 */

#include <arpa/inet.h> // socket, bind, sendto, recvfrom, htons
#include <fstream>     // ifstream
#include <iostream>    // cout
#include <string>      // string
#include <unistd.h>    // close

using namespace std;

int main() {
    // 1. Create UDP socket (AF_INET = IPv4, SOCK_DGRAM = UDP, connectionless)
    int srv = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Setup server address (any local IP, port 8081)
    sockaddr_in addr{}, cli{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket to port 8081 (UDP has NO listen() or accept())
    if (::bind(srv, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Bind failed!\n";
        return 1;
    }
    cout << "UDP Server waiting on port 8081...\n";

    // 4. Receive filename datagrams and reply to each client
    while (true) {
        socklen_t len = sizeof(cli);
        char file[256] = {0}, buf[1024];
        int n = recvfrom(srv, file, 255, 0, (sockaddr*)&cli, &len); // Also captures client addr
        if (n <= 0) continue;

        cout << "Requested: " << file << "\n";
        ifstream f(file, ios::binary); // Open file
        if (!f) {
            string err = "Error: File not found!";
            sendto(srv, err.c_str(), err.size(), 0, (sockaddr*)&cli, len);
        } else {
            while (f.read(buf, sizeof(buf)) || f.gcount() > 0)
                sendto(srv, buf, f.gcount(), 0, (sockaddr*)&cli, len); // Send chunks
        }
        sendto(srv, "", 0, 0, (sockaddr*)&cli, len); // Send 0-byte EOF marker
    }
}

/* ============================================================================
 * PYTHON EQUIVALENT
 * ============================================================================ */
#if 0
import os, socket

with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as srv:
    srv.bind(("0.0.0.0", 8081))
    print("UDP Server waiting on port 8081...")
    while True:
        data, cli = srv.recvfrom(256)
        name = data.decode().strip()
        if not os.path.isfile(name):
            srv.sendto(b"Error: File not found!", cli)
        else:
            with open(name, "rb") as f:
                while chunk := f.read(1024):
                    srv.sendto(chunk, cli)
        srv.sendto(b"", cli)  # 0-byte EOF marker
#endif

/* ============================================================================
 * VIVA VARIATIONS / ERROR DEMOS:
 * 1. Remove `sendto(srv, "", 0, ...)` -> Client hangs at recvfrom() even after file ends!
 * 2. Forget `socklen_t len = sizeof(cli);` -> recvfrom() cannot store client address.
 * ============================================================================ */
