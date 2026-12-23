#pragma once
#include <vector>
#include "mod.hpp"

using Table = std::vector<std::vector<long long>>;

// [region tables]
// set[n][k]: n labelled items into k non-empty unlabelled groups.
// loop[n][k]: permutations of n items with exactly k cycles.
struct Stirling {
    Table set, loop;
    explicit Stirling(int n)
        : set(n + 1, std::vector<long long>(n + 1, 0)), loop(set) {
        set[0][0] = loop[0][0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int k = 1; k <= i; ++k) {
                set[i][k] = (set[i - 1][k - 1] + k * set[i - 1][k]) % MOD;
                loop[i][k] = (loop[i - 1][k - 1] + (i - 1) * loop[i - 1][k]) % MOD;
            }
    }
};
// [endregion]

// [region single]
// One second-kind number by inclusion-exclusion over the empty boxes. 0 <= k <= n.
inline long long set_number(int n, int k) {
    Binom choose(k);
    long long onto = 0;
    for (int i = 0; i <= k; ++i) {
        long long term = choose(k, i) * power(k - i, n) % MOD;
        onto = (onto + (i % 2 ? MOD - term : term)) % MOD;
    }
    return onto * choose.g[k] % MOD;        // the k boxes have no names
}
// [endregion]

// [region powersum]
// 0^m + 1^m + ... + n^m modulo MOD, for huge n and small m (0^0 counts as 1).
inline long long power_sum(long long n, int m) {
    Stirling s(m);
    long long total = 0, falling = 1, up = (n % MOD + 1) % MOD;
    for (int k = 0; k <= m; ++k) {
        falling = falling * ((up - k + MOD) % MOD) % MOD;          // (n+1) n ... (n+1-k)
        long long term = falling * power(k + 1, MOD - 2) % MOD;    // k! * C(n+1, k+1)
        total = (total + s.set[m][k] * term) % MOD;
    }
    return total;
}
// [endregion]
