#pragma once
#include <algorithm>
#include <utility>
#include <vector>

// [region pairing]
// Smallest and largest possible a[0]*b[p0] + a[1]*b[p1] + ... over all pairings p.
inline std::pair<long long, long long> pairing_range(std::vector<long long> a, std::vector<long long> b) {
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    long long low = 0, high = 0;
    std::size_t n = a.size();
    for (std::size_t i = 0; i < n; ++i) {
        low += a[i] * b[n - 1 - i];  // small with large
        high += a[i] * b[i];         // small with small, large with large
    }
    return {low, high};
}
// [endregion]
