#pragma once
#include <vector>

// [region build]
// An ordering of 1..n with no x before y before z where x + z = 2y.
// Take such an ordering of the odd places, then of the even places.
inline std::vector<long long> spread(long long n) {
    if (n == 1) return {1};
    std::vector<long long> out;
    for (long long v : spread((n + 1) / 2)) out.push_back(2 * v - 1);  // odd numbers
    for (long long v : spread(n / 2)) out.push_back(2 * v);            // even numbers
    return out;
}
// [endregion]

// [region kth]
// The k-th entry (from 1) of the same ordering, without building it.
inline long long spread_at(long long n, long long k) {
    if (n == 1) return 1;
    long long odds = (n + 1) / 2;
    if (k <= odds) return 2 * spread_at(odds, k) - 1;
    return 2 * spread_at(n / 2, k - odds);
}
// [endregion]
