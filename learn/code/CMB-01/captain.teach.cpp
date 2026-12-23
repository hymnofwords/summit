// Example problem E1 of CMB-01.06 "Teams with a captain", teaching version.
// Input: t, then t lines "n c": n players (1 <= n <= 10^18), c = 1 or 2.
// c = 1: count the ways to pick a team (any non-empty group of players) and a captain from the team.
// c = 2: also pick a different vice-captain from the team.
// Print each count modulo 10^9 + 7.
#include <iostream>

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

// [region captain]
long long teams(long long n, int c) {
    if (n < c) return 0;                                   // not enough players for the roles
    long long roles = n % MOD;                             // the captain: any of the n players
    if (c == 2) roles = roles * ((n - 1) % MOD) % MOD;     // the vice-captain: any of the other n - 1
    return roles * modpow(2, n - c) % MOD;                 // every other player: in the team or not
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        long long n;
        int c;
        std::cin >> n >> c;
        std::cout << teams(n, c) << '\n';
    }
    return 0;
}
