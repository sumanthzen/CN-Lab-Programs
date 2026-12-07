/*
 * Program 14: Congestion Control using Leaky Bucket Algorithm
 * Compile & Run:
 *   g++ -std=c++17 leaky_bucket.cpp -o leaky_bucket && ./leaky_bucket
 */

#include <algorithm> // For min()
#include <iostream>  // For cin, cout

using namespace std;

int main() {
    int capacity, outRate, n;

    // Step 1: Read bucket capacity, constant output rate, and packet count
    cout << "Enter Bucket Capacity: ";
    cin >> capacity;

    cout << "Enter Output Rate (bytes/packets per tick): ";
    cin >> outRate;

    cout << "Enter Number of Packets: ";
    cin >> n;

    int bucket = 0; // Current data stored in the bucket (starts empty)

    // Step 2: Process each incoming packet one by one
    for (int i = 1; i <= n; i++) {
        int pkt;
        cout << "\nEnter size of packet " << i << ": ";
        cin >> pkt;

        // Check if adding this packet exceeds the bucket capacity
        if (pkt + bucket > capacity) {
            // Overflow: drop the incoming packet; existing bucket data stays
            cout << "Packet " << i << " (size " << pkt
                 << ") -> DROPPED (Overflow: " << pkt << " + " << bucket
                 << " > " << capacity << ")\n";
        } else {
            // Packet fits inside the bucket: add it to the buffer
            bucket += pkt;
            cout << "Packet " << i << " (size " << pkt << ") -> Accepted ("
                 << bucket << "/" << capacity << ")\n";
        }

        // Leak/transmit at the constant output rate (cannot send more than what's in bucket)
        int sent = min(bucket, outRate);
        bucket -= sent;

        cout << "Sent: " << sent << " | Remaining in bucket: " << bucket << "\n";
    }

    // Step 3: Drain any data left in the bucket after all packets have arrived
    int step = 1;
    while (bucket > 0) {
        int sent = min(bucket, outRate);
        bucket -= sent;
        cout << "\nDraining step " << step++ << " -> Sent: " << sent
             << " | Remaining in bucket: " << bucket << "\n";
    }

    return 0;
}

/* ============================================================================
 * PYTHON EQUIVALENT (inside #if 0 ... #endif so C++ compiler ignores it)
 * To run Python version: copy lines below to leaky_bucket.py and run python3
 * ============================================================================ */
#if 0
def leaky_bucket():
    # Read bucket parameters from the user
    capacity = int(input("Enter Bucket Capacity: "))
    out_rate = int(input("Enter Output Rate: "))
    n = int(input("Enter Number of Packets: "))

    bucket = 0  # Initially empty

    for i in range(1, n + 1):
        pkt = int(input(f"\nEnter size of packet {i}: "))

        # Check for overflow before adding packet
        if pkt + bucket > capacity:
            print(f"Packet {i} (size {pkt}) -> DROPPED (Overflow: {pkt} + {bucket} > {capacity})")
        else:
            bucket += pkt
            print(f"Packet {i} (size {pkt}) -> Accepted ({bucket}/{capacity})")

        # Transmit up to out_rate without going negative
        sent = min(bucket, out_rate)
        bucket -= sent
        print(f"Sent: {sent} | Remaining in bucket: {bucket}")

    # Drain remaining buffered data
    step = 1
    while bucket > 0:
        sent = min(bucket, out_rate)
        bucket -= sent
        print(f"\nDraining step {step} -> Sent: {sent} | Remaining in bucket: {bucket}")
        step += 1

if __name__ == "__main__":
    leaky_bucket()
#endif

/* ============================================================================
 * VARIATIONS & ERROR-EXPOSING EXPERIMENTS (for Viva / Lab Demos)
 * ============================================================================
 *
 * 1. Exposing Underflow Bug (What happens if you don't use min(bucket, outRate)):
 *    Replace:
 *      int sent = min(bucket, outRate);
 *      bucket -= sent;
 *    With:
 *      bucket -= outRate;
 *    Result: If packet size = 3 and outRate = 4, bucket becomes -1 (impossible!),
 *    corrupting capacity checks on future packets.
 *
 * 2. Exposing "Frozen Bucket" Bug (Leaking only inside the 'else' branch):
 *    If you move `sent = min(bucket, outRate); bucket -= sent;` inside `else`,
 *    then when a packet overflows and gets dropped, NOTHING leaks during that
 *    time tick, keeping the bucket artificially full!
 *
 * 3. Demonstrating Final Draining Loop:
 *    Use Capacity = 10, Output Rate = 4, No. of Packets = 1, Packet size = 9.
 *    Tick 1: Accepts 9, sends 4, remaining = 5.
 *    Drain 1: Sends 4, remaining = 1.
 *    Drain 2: Sends 1, remaining = 0.
 *
 * 4. Negative Packet Size Validation (Edge Case):
 *    Add `if (pkt < 0) { cout << "Invalid packet size!\n"; continue; }`
 *    before the overflow check to guard against invalid negative input.
 * ============================================================================ */
