// Rabin - Karp Algorithm for Pattern Searching

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Returns all 0-based starting indices where `pattern` occurs in `text`
vector<int> rabinKarp(const string& text, const string& pattern) {
    vector<int> matches;
    int n = text.size();
    int m = pattern.size();

    if (m == 0 || m > n) return matches;

    const long long d = 256;          // Number of characters in the input alphabet (ASCII)
    const long long q = 1000000007;   // Large prime modulus to minimize hash collisions

    long long pHash = 0;  // Hash value for pattern
    long long tHash = 0;  // Hash value for current window of text
    long long h = 1;      // Value of pow(d, m - 1) % q

    // Precompute h = (d^(m - 1)) % q
    for (int i = 0; i < m - 1; i++) {
        h = (h * d) % q;
    }

    // Calculate initial hash values for pattern and first window of text
    for (int i = 0; i < m; i++) {
        pHash = (d * pHash + pattern[i]) % q;
        tHash = (d * tHash + text[i]) % q;
    }

    // Slide the pattern over text one character at a time
    for (int i = 0; i <= n - m; i++) {
        // If hashes match, verify characters one by one to rule out collisions
        if (pHash == tHash) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (text[i + j] != pattern[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                matches.push_back(i);
            }
        }

        // Compute hash for the next window: remove leading char, add trailing char
        if (i < n - m) {
            tHash = (d * (tHash - text[i] * h) + text[i + m]) % q;

            // Ensure hash stays non-negative
            if (tHash < 0) {
                tHash += q;
            }
        }
    }

    return matches;
}

int main() {
    string text = "ABCCDDAEFGABCD";
    string pattern = "ABCD";

    vector<int> result = rabinKarp(text, pattern);

    if (result.empty()) {
        cout << "Pattern not found.\n";
    } else {
        cout << "Pattern found at indices: ";
        for (int idx : result) {
            cout << idx << " ";
        }
        cout << "\n";
    }

    return 0;
}