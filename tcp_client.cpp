/*
 * Program 15 (Client): Simple TCP File Transfer Client
 * Compile & Run: g++ -std=c++17 tcp_client.cpp -o tcp_client && ./tcp_client
 */

#include <arpa/inet.h> // socket, connect, send, recv, inet_pton, htons
#include <iostream>    // cin, cout
#include <string>      // string
#include <unistd.h>    // close

using namespace std;

int main() {
    // 1. Create TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Set server IP (localhost 127.0.0.1) and port (8080)
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    // 3. Connect to server (3-way handshake); fails immediately if server is off
    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    // 4. Send filename to server
    string file;
    cout << "Enter filename: ";
    cin >> file;
    send(sock, file.c_str(), file.size(), 0);

    // 5. Receive and print file contents until server closes connection (n == 0)
    cout << "\n--- File Contents ---\n";
    char buf[1024];
    int n;
    while ((n = recv(sock, buf, 1023, 0)) > 0) {
        buf[n] = '\0'; // Null-terminate chunk before printing
        cout << buf;
    }
    cout << "\n---------------------\n";

    close(sock); // 6. Close socket
    return 0;
}

/* ============================================================================
 * PYTHON EQUIVALENT
 * ============================================================================ */
#if 0
import socket

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    try:
        s.connect(("127.0.0.1", 8080))
    except ConnectionRefusedError:
        print("Connection failed!")
        raise SystemExit(1)

    s.sendall(input("Enter filename: ").strip().encode())
    print("\n--- File Contents ---")
    while data := s.recv(1024):
        print(data.decode(), end="")
    print("\n---------------------")
#endif

/* ============================================================================
 * VIVA VARIATIONS / ERROR DEMOS:
 * 1. Run without server -> TCP immediately prints "Connection failed!" (ECONNREFUSED).
 * 2. Remove `buf[n] = '\0';` -> Prints random garbage memory after the file text.
 * ============================================================================ */
