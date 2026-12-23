// Power sums modulo 10^9+7, teaching version.
// Input: q, then q lines "k n" (k is 1, 2 or 3; 1 <= n <= 3 * 10^9). Output per query: (1^k + 2^k + ... + n^k) mod 1000000007.
#include <iostream>

// [region solve]
const long long MOD = 1'000'000'007;

long long power(long long base, long long e) {
    long long result = 1;
    base %= MOD;
    while (e > 0) {
        if (e & 1) result = result * base % MOD;
        base = base * base % MOD;
        e >>= 1;
    }
    return result;
}

// "Divide by d" means "multiply by the inverse of d". MOD is prime, so inverse(d) = d^(MOD-2).
long long inverse(long long d) { return power(d, MOD - 2); }

// Closed forms:  k=1: n(n+1)/2    k=2: n(n+1)(2n+1)/6    k=3: (n(n+1)/2)^2.
// Reduce n and every factor modulo MOD first, multiply, and only then multiply by the inverse of the divisor.
long long powerSum(int k, long long n) {
    long long a = n % MOD, b = (n + 1) % MOD, c = (2 * n + 1) % MOD;
    if (k == 1) return a * b % MOD * inverse(2) % MOD;
    if (k == 2) return a * b % MOD * c % MOD * inverse(6) % MOD;
    long long t = a * b % MOD * inverse(2) % MOD;
    return t * t % MOD;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        int k;
        long long n;
        std::cin >> k >> n;
        std::cout << powerSum(k, n) << "\n";
    }
}
