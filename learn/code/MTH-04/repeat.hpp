#pragma once
#include <vector>

// [region repunit]
// Smallest number of copies of digit d whose value is divisible by n, or -1.
// Only the remainder matters, and there are n of them, so n steps are enough.
inline long long shortest_run(long long n, int d) {
    long long r = 0;
    for (long long k = 1; k <= n; ++k) {
        r = (r * 10 + d) % n;
        if (r == 0) return k;
    }
    return -1;
}
// [endregion]
