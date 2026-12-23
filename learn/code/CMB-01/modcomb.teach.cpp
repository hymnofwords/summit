// n choose k modulo the prime 10^9 + 7 with factorial and inverse factorial tables, teaching version.
// Input: q, then q lines "n k" with 0 <= n <= 10^6 (k may be any integer). Output: C(n, k) mod 10^9 + 7.
#include <iostream>
#include <vector>

const long long MOD = 1000000007;   // a prime

// [region modpow]
// base^exp mod MOD by binary exponentiation: O(log exp) multiplications.
long long modpow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;   // this bit of exp is 1: take the current square
        base = base * base % MOD;                    // base, base^2, base^4, base^8, ...
        exp >>= 1;
    }
    return result;
}
// [endregion]

// [region tables]
std::vector<long long> fact, invFact;

void buildTables(int maxN) {                         // needs maxN < MOD
    fact.assign(maxN + 1, 1);
    invFact.assign(maxN + 1, 1);
    for (int i = 1; i <= maxN; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[maxN] = modpow(fact[maxN], MOD - 2);     // Fermat: x^(p-2) is the inverse of x
    for (int i = maxN; i >= 1; i--) invFact[i - 1] = invFact[i] * i % MOD;   // 1/(i-1)! = i/i!
}

long long binom(int n, int k) {                      // 0 <= n <= maxN
    if (k < 0 || k > n) return 0;
    return fact[n] * invFact[k] % MOD * invFact[n - k] % MOD;
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    buildTables(1000000);
    int q;
    std::cin >> q;
    while (q--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << binom(n, k) << '\n';
    }
    return 0;
}
