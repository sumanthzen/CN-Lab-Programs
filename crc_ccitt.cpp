/*
 * Program 17: Error Detecting Code using CRC-CCITT (16-bit)
 * Generator Polynomial: x^16 + x^12 + x^5 + 1  ->  10001000000100001 (17 bits)
 * Compile & Run:
 *   g++ -std=c++17 crc_ccitt.cpp -o crc_ccitt && ./crc_ccitt
 */

#include <iostream> // For cin, cout
#include <string>   // For string

using namespace std;

// Standard 17-bit generator for 16-bit CRC-CCITT (x^16 + x^12 + x^5 + 1)
const string GEN = "10001000000100001";

// Performs Modulo-2 division (XOR) of 'msg' by 'gen' and returns the 16-bit remainder
string mod2div(string msg, const string& gen) {
    int g = gen.length();         // 17 bits
    int steps = msg.length() - g; // Number of XOR alignment positions

    for (int i = 0; i <= steps; i++) {
        // Only XOR when the current leading bit is '1'
        if (msg[i] == '1') {
            for (int j = 0; j < g; j++) {
                // Modulo-2 subtraction is identical to XOR: same -> '0', diff -> '1'
                msg[i + j] = (msg[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    // Last (g - 1) = 16 bits are the remainder
    return msg.substr(msg.length() - (g - 1));
}

// Helper to verify input contains only '0' and '1'
bool isBinary(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (c != '0' && c != '1') return false;
    }
    return true;
}

int main() {
    string data;
    cout << "CRC-CCITT (16-bit) Generator: " << GEN << "\n";
    cout << "Enter binary data (e.g., 110101): ";
    cin >> data;

    if (!isBinary(data)) {
        cout << "Invalid input! Please enter only 0s and 1s.\n";
        return 1;
    }

    // --- SENDER SIDE ---
    // 1. Append 16 zeros (degree of generator polynomial) to the data
    string padded = data + string(GEN.length() - 1, '0');

    // 2. Compute 16-bit CRC checksum
    string crc = mod2div(padded, GEN);

    // 3. Transmitted codeword = original data + 16-bit CRC
    string codeword = data + crc;

    cout << "\n--- Sender Output ---\n";
    cout << "Appended Data (with 16 zeros): " << padded << "\n";
    cout << "CRC-CCITT Checksum (16-bit)  : " << crc << "\n";
    cout << "Transmitted Codeword (" << codeword.length() << "-bit): " << codeword << "\n";

    // --- RECEIVER SIDE ---
    string received;
    cout << "\n--- Receiver Side ---\n";
    cout << "Enter Received Codeword (paste exact or flip bits to simulate error): ";
    cin >> received;

    if (!isBinary(received) || received.length() < GEN.length()) {
        cout << "Invalid codeword! Must be binary and at least " << GEN.length() << " bits.\n";
        return 1;
    }

    // Divide received codeword by the same generator polynomial (NO extra zeros!)
    string rem = mod2div(received, GEN);

    // If remainder has any '1', an error occurred during transmission
    if (rem.find('1') != string::npos) {
        cout << "Error detected! Remainder: " << rem << "\n";
    } else {
        cout << "No Error detected! Remainder: " << rem << "\n";
    }

    return 0;
}

/* ============================================================================
 * PYTHON EQUIVALENT (inside #if 0 ... #endif)
 * To run Python version: save below as crc_ccitt.py and run python3 crc_ccitt.py
 * ============================================================================ */
#if 0
GEN = "10001000000100001"  # x^16 + x^12 + x^5 + 1

def mod2div(msg: str, gen: str) -> str:
    bits = list(msg)
    g = len(gen)
    for i in range(len(bits) - g + 1):
        if bits[i] == "1":
            for j in range(g):
                bits[i + j] = "0" if bits[i + j] == gen[j] else "1"
    return "".join(bits[-(g - 1):])

data = input("Enter binary data (e.g., 110101): ").strip()
padded = data + "0" * (len(GEN) - 1)
crc = mod2div(padded, GEN)
codeword = data + crc

print(f"\nCRC-CCITT Checksum (16-bit): {crc}")
print(f"Transmitted Codeword ({len(codeword)}-bit): {codeword}")

received = input("\nEnter Received Codeword: ").strip()
rem = mod2div(received, GEN)
if "1" in rem:
    print(f"Error detected! Remainder: {rem}")
else:
    print(f"No Error detected! Remainder: {rem}")
#endif

/* ============================================================================
 * VARIATIONS & ERROR-EXPOSING EXPERIMENTS (for Viva / Lab Demos)
 * ============================================================================
 *
 * 1. Exposing Generator Mismatch:
 *    Change GEN on the receiver side (e.g., flip a bit in GEN) while keeping
 *    sender's GEN unchanged. Even an uncorrupted codeword will fail with
 *    "Error detected!", proving sender and receiver MUST agree on G(x).
 *
 * 2. Exposing What Happens If You Append Zeros on Receiver Too:
 *    If receiver accidentally computes `mod2div(received + "0000000000000000", GEN)`,
 *    the remainder is STILL 0 for a valid codeword (because 0 * x^16 mod G = 0),
 *    Wait—for corrupted codewords, the remainder changes (multiplied by x^16 mod G),
 *    which still detects errors, though standard syndrome checking divides
 *    `received` directly without extra padding!
 *
 * 3. Using Wrong Polynomial (Burst Error Undetected Demo):
 *    If you replace the 17-bit GEN with a tiny weak generator like `"101"` (CRC-2),
 *    flipping two bits 2 positions apart (e.g., error pattern `101`) gives
 *    Remainder = `00` ("No Error detected!"), exposing an UNDETECTED error!
 *    With CRC-CCITT (16-bit), any burst error <= 16 bits is ALWAYS caught.
 *
 * 4. Quick Automated 4-Case Test (Data = 110101):
 *    - Case 1 (No Error)      : Enter exact 22-bit codeword -> No Error!
 *    - Case 2 (Data 1-bit)    : Flip bit 0 (1->0)           -> Error detected!
 *    - Case 3 (CRC 1-bit)     : Flip last bit (bit 21)      -> Error detected!
 *    - Case 4 (Burst 4-bit)   : Flip 4 middle bits          -> Error detected!
 * ============================================================================ */
