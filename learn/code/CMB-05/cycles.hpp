#pragma once
#include <vector>
#include "mod.hpp"

// [region allowed]
// p[m] = permutations of m items in which every loop length L has allowed[L] true.
inline std::vector<long long> allowed_permutations(int n, const std::vector<int>& allowed) {
    std::vector<long long> p(n + 1, 0);
    p[0] = 1;
    for (int m = 1; m <= n; ++m) {
        long long partners = 1;                         // (m-1)(m-2)...(m-L+1)
        for (int len = 1; len <= m; ++len) {             // len = loop holding the first item
            if (allowed[len]) p[m] = (p[m] + partners * p[m - len]) % MOD;
            partners = partners * (m - len) % MOD;
        }
    }
    return p;
}
// [endregion]

// [region functions]
// Functions from n labels to n labels whose every cycle has an allowed length. n >= 1.
inline long long allowed_functions(int n, const std::vector<int>& allowed) {
    std::vector<long long> p = allowed_permutations(n, allowed);
    Binom choose(n);
    long long total = 0;
    for (int c = 1; c <= n; ++c) {                      // c = number of vertices on cycles
        long long hang = c == n ? 1 : c * power(n, n - c - 1) % MOD;   // forest rooted at them
        total = (total + choose(n, c) * p[c] % MOD * hang) % MOD;
    }
    return total;
}
// [endregion]

// [region type]
// Permutations with count[L] loops of length L, for L = 1..count.size()-1.
inline long long of_cycle_type(const std::vector<int>& count) {
    int n = 0;
    for (int len = 1; len < static_cast<int>(count.size()); ++len) n += len * count[len];
    Binom choose(n);
    long long ways = choose.f[n];
    for (int len = 1; len < static_cast<int>(count.size()); ++len) {
        ways = ways * power(power(len, count[len]), MOD - 2) % MOD;   // rotations of each loop
        ways = ways * choose.g[count[len]] % MOD;                     // order among equal loops
    }
    return ways;
}
// [endregion]
