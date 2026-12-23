// Brute force for "Committee with a rule": tries every subset of the s + j people as a bitmask.
// People 0 .. s-1 are seniors, s .. s+j-1 are juniors. Only for s + j <= 16.
#include <iostream>

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int s, j, k;
        std::cin >> s >> j >> k;
        int n = s + j;
        long long found = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int size = 0, seniors = 0;
            for (int p = 0; p < n; p++)
                if (mask >> p & 1) { size++; if (p < s) seniors++; }
            if (size == k && seniors >= 1 && size - seniors >= 1) found++;
        }
        std::cout << found << '\n';
    }
    return 0;
}
