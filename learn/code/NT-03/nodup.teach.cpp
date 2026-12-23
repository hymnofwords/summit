// Strings with no equal neighbours, teaching version.
// Input: q, then q lines "k n" (1 <= k <= 10^9, 1 <= n <= 10^18). Output per query: how many strings of length n over an
// alphabet of k letters have no two equal letters side by side, modulo 1000000007.
#include <iostream>

// [region solve]
const long long MOD = 1'000'000'007;

// base^e mod MOD by halving the exponent: square the base for each bit of e, and multiply the
// answer by the current square whenever that bit is 1.
long long power(long long base, unsigned long long e) {
    base %= MOD;
    long long result = 1;
    while (e > 0) {
        if (e & 1) result = result * base % MOD;
        base = base * base % MOD;
        e >>= 1;
    }
    return result;
}

// The first letter has k choices; each later letter has k - 1 (anything but its left neighbour).
long long noEqualNeighbours(long long k, unsigned long long n) {
    return k % MOD * power(k - 1, n - 1) % MOD;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        long long k;
        unsigned long long n;
        std::cin >> k >> n;
        std::cout << noEqualNeighbours(k, n) << "\n";
    }
}
