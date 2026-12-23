// Example problem E1 of CMB-01.04 "Playlist shuffles", teaching version.
// Input: t, then t lines "n k": n different songs (1 <= n <= 10^6), k of them slow (0 <= k <= n).
// Print the number of orders of all n songs with no two slow songs next to each other, modulo 10^9 + 7.
#include <iostream>
#include <vector>

const long long MOD = 1000000007;

long long modpow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

std::vector<long long> fact, invFact;

void buildTables(int maxN) {
    fact.assign(maxN + 1, 1);
    invFact.assign(maxN + 1, 1);
    for (int i = 1; i <= maxN; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[maxN] = modpow(fact[maxN], MOD - 2);
    for (int i = maxN; i >= 1; i--) invFact[i - 1] = invFact[i] * i % MOD;
}

long long binom(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invFact[k] % MOD * invFact[n - k] % MOD;
}

// [region shuffles]
long long shuffles(int n, int k) {
    int fast = n - k;
    long long orderFast = fact[fast];               // 1. the fast songs in a row, in any order
    long long gaps = binom(fast + 1, k);            // 2. choose k of the fast + 1 gaps around them
    long long orderSlow = fact[k];                  // 3. the slow songs into the chosen gaps, in any order
    return orderFast * gaps % MOD * orderSlow % MOD;
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    buildTables(1000001);
    int t;
    std::cin >> t;
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << shuffles(n, k) << '\n';
    }
    return 0;
}
