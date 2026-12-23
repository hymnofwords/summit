#pragma once
#include <algorithm>
#include <vector>

// Sum of (largest - smallest) over all non-empty subsets, modulo MOD.
// [region solve]
long long sum_spread(std::vector<long long> a) {
    const long long MOD = 1'000'000'007;
    std::sort(a.begin(), a.end());
    int n = static_cast<int>(a.size());
    std::vector<long long> pow2(n, 1);
    for (int i = 1; i < n; ++i) pow2[i] = pow2[i - 1] * 2 % MOD;
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        // a[i] is the largest of 2^i subsets and the smallest of 2^(n-1-i)
        long long times = (pow2[i] - pow2[n - 1 - i] + MOD) % MOD;
        long long value = (a[i] % MOD + MOD) % MOD;
        total = (total + value * times) % MOD;
    }
    return total;
}
// [endregion]
