// Harmonic sum modulo a prime, teaching version.
// Input: p and n (p prime, 1 <= n < p, n <= 10^6, p <= 10^9+7). Output: (1/1 + 1/2 + ... + 1/n) mod p,
// where 1/i means the inverse of i modulo p.
#include <iostream>

// [region solve]
// base^e mod p by halving the exponent (all values below p, so every product is below p^2 < 2^63).
long long power(long long base, long long e, long long p) {
    long long result = 1 % p;
    base %= p;
    while (e > 0) {
        if (e & 1) result = result * base % p;
        base = base * base % p;
        e >>= 1;
    }
    return result;
}

// Fermat: for a prime p and a not divisible by p, a^(p-1) = 1, so a * a^(p-2) = 1.
long long inverse(long long a, long long p) {
    return power(a, p - 2, p);
}

long long harmonicMod(long long n, long long p) {
    long long sum = 0;
    for (long long i = 1; i <= n; ++i) sum = (sum + inverse(i, p)) % p;
    return sum;
}
// [endregion]

int main() {
    long long p, n;
    std::cin >> p >> n;
    std::cout << harmonicMod(n, p) << "\n";
}
