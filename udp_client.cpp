/*
 * Program 16 (Client): Simple UDP File Transfer Client
 * Compile & Run: g++ -std=c++17 udp_client.cpp -o udp_client && ./udp_client
 */

#include <arpa/inet.h> // socket, sendto, recvfrom, inet_pton, htons
#include <iostream>    // cin, cout
#include <string>      // string
#include <unistd.h>    // close

using namespace std;

int main() {
    // 1. Create UDP socket (connectionless -> no connect() needed)
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Set server IP (localhost 127.0.0.1) and port (8081)
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    // 3. Send filename directly to server using sendto()
    string file;
    cout << "Enter filename: ";
    cin >> file;
    sendto(sock, file.c_str(), file.size(), 0, (sockaddr*)&addr, sizeof(addr));

    // 4. Receive datagrams until 0-byte EOF datagram arrives
    cout << "\n--- File Contents ---\n";
    char buf[1024];
    int n;
    while ((n = recvfrom(sock, buf, 1023, 0, nullptr, nullptr)) > 0) {
        buf[n] = '\0'; // Null-terminate chunk before printing
        cout << buf;
    }
    cout << "\n---------------------\n";

    close(sock); // 5. Close socket
    return 0;
}

/* ============================================================================
 * PYTHON EQUIVALENT
 * ============================================================================ */
#if 0
import socket

with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
    name = input("Enter filename: ").strip().encode()
    s.sendto(name, ("127.0.0.1", 8081))

    print("\n--- File Contents ---")
    while True:
        data, _ = s.recvfrom(1024)
        if not data:
            break
        print(data.decode(), end="")
    print("\n---------------------")
#endif

/* ============================================================================
 * VIVA VARIATIONS / ERROR DEMOS:
 * 1. Run without server -> sendto() succeeds (no connection!), then client sits
 *    waiting forever at recvfrom()! (Classic UDP vs TCP viva demo.)
 * 2. Add timeout (SO_RCVTIMEO) before recvfrom() to avoid hanging indefinitely.
 * ============================================================================ */
