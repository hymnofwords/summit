#pragma once
#include <algorithm>
#include <vector>
#include "mod.hpp"

// dp[s] = number of ways to reach total s: the coefficient of x^s.
// [region factors]
// Multiply by 1 + x^w + ... + x^(copies*w), written as (1 - x^((copies+1)w)) / (1 - x^w).
inline void add_kind(std::vector<long long>& dp, int w, long long copies) {
    int top = static_cast<int>(dp.size()) - 1;
    long long cut = (copies + 1) * w;
    for (int s = top; s >= cut; --s) dp[s] = (dp[s] - dp[s - static_cast<int>(cut)] + MOD) % MOD;
    for (int s = w; s <= top; ++s) dp[s] = (dp[s] + dp[s - w]) % MOD;
}
// The exact inverse: divide by the same factor.
inline void remove_kind(std::vector<long long>& dp, int w, long long copies) {
    int top = static_cast<int>(dp.size()) - 1;
    long long cut = (copies + 1) * w;
    for (int s = top; s >= w; --s) dp[s] = (dp[s] - dp[s - w] + MOD) % MOD;
    for (int s = static_cast<int>(std::min<long long>(cut, top + 1)); s <= top; ++s)
        dp[s] = (dp[s] + dp[s - static_cast<int>(cut)]) % MOD;
}
// [endregion]

// [region connected]
// d[n] = connected graphs on n labelled vertices, from all graphs = sets of connected ones.
inline std::vector<long long> connected_graphs(int n) {
    Binom choose(n);
    std::vector<long long> all(n + 1), d(n + 1, 0);
    for (int i = 0; i <= n; ++i) all[i] = power(2, 1LL * i * (i - 1) / 2);
    for (int m = 1; m <= n; ++m) {
        d[m] = all[m];
        for (int k = 1; k < m; ++k)        // k = size of the piece holding vertex 1
            d[m] = (d[m] - choose(m - 1, k - 1) * d[k] % MOD * all[m - k] % MOD + MOD) % MOD;
    }
    return d;
}
// [endregion]
