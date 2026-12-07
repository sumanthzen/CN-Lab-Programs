/*
 * Program 15 (Server): Simple TCP File Transfer Server
 * Compile & Run: g++ -std=c++17 tcp_server.cpp -o tcp_server && ./tcp_server
 */

#include <arpa/inet.h> // socket, bind, listen, accept, send, recv, htons
#include <fstream>     // ifstream
#include <iostream>    // cout
#include <string>      // string
#include <unistd.h>    // close

using namespace std;

int main() {
    // 1. Create TCP socket (AF_INET = IPv4, SOCK_STREAM = TCP)
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)); // Avoid "Address in use"

    // 2. Setup server address (any local IP, port 8080)
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket to port 8080 and start listening
    if (::bind(srv, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Bind failed!\n";
        return 1;
    }
    listen(srv, 5);
    cout << "TCP Server listening on port 8080...\n";

    // 4. Accept and serve clients one by one
    while (true) {
        int cli = accept(srv, nullptr, nullptr); // Wait for client connection

        char file[256] = {0}, buf[1024];
        int n = recv(cli, file, 255, 0);         // Receive requested filename
        if (n > 0) {
            cout << "Requested: " << file << "\n";
            ifstream f(file, ios::binary);       // Open file
            if (!f) {
                string err = "Error: File not found!";
                send(cli, err.c_str(), err.size(), 0);
            } else {
                while (f.read(buf, sizeof(buf)) || f.gcount() > 0)
                    send(cli, buf, f.gcount(), 0); // Send file in chunks
            }
        }
        close(cli); // Closing client socket sends EOF (0 bytes) to client
    }
}

/* ============================================================================
 * PYTHON EQUIVALENT
 * ============================================================================ */
#if 0
import os, socket

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as srv:
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    srv.bind(("0.0.0.0", 8080))
    srv.listen(5)
    print("TCP Server listening on port 8080...")
    while True:
        cli, _ = srv.accept()
        with cli:
            name = cli.recv(256).decode().strip()
            if not os.path.isfile(name):
                cli.sendall(b"Error: File not found!")
            else:
                with open(name, "rb") as f:
                    cli.sendall(f.read())
#endif

/* ============================================================================
 * VIVA VARIATIONS / ERROR DEMOS:
 * 1. Remove `close(cli);` -> Client hangs forever waiting for EOF on recv().
 * 2. Use `htons(8080)` -> Without htons(), byte order flips & client can't connect.
 * 3. Use `::bind` -> Needed with `using namespace std;` so it won't clash with std::bind.
 * ============================================================================ */
