#pragma once
#include "mod.hpp"

// [region ballot]
// Orders of a votes for Ada and b for Ben in which Ada's lead never drops below -t.
inline long long lead_at_least(const Binom& choose, int a, int b, int t) {
    if (a - b < -t) return 0;                       // the final lead already breaks the rule
    return (choose(a + b, b) - choose(a + b, b - t - 1) + MOD) % MOD;
}
// [endregion]

// [region walls]
// Walks of n steps of +1 or -1 from s to e that stay in [lo, hi]; needs lo <= s, e <= hi.
inline long long walks_between(const Binom& choose, int n, int s, int e, int lo, int hi) {
    if ((n + e - s) % 2 != 0) return 0;
    long long width = hi - lo + 2;                  // distance between the two forbidden heights
    long long direct = (n + e - s) / 2;             // up-steps of a walk ending at e
    long long mirror = (n - e - s) / 2 + lo - 1;    // up-steps of a walk ending at 2(lo-1) - e
    long long total = 0, reach = n / width + 2;
    for (long long k = -reach; k <= reach; ++k)
        total = (total + choose(n, direct + k * width) - choose(n, mirror + k * width) + MOD) % MOD;
    return total;
}
// [endregion]
