#pragma once
#include <vector>
#include "digits.hpp"

// How many x in [0, n] have no digit twice. 0 counts.
// [region mask]
struct Distinct {
    std::vector<int> limit;
    std::vector<std::vector<long long>> memo;  // [pos][mask], free and started

    explicit Distinct(long long n)
        : limit(digits_of(n)), memo(limit.size(), std::vector<long long>(1024, -1)) {}

    // mask: bit d is set when digit d has been written.
    long long go(int pos, int mask, bool tight) {
        if (pos == (int)limit.size()) return 1;
        bool started = mask != 0;  // the first real digit sets a bit, so no extra flag
        if (!tight && started && memo[pos][mask] != -1) return memo[pos][mask];
        int top = tight ? limit[pos] : 9;
        long long total = 0;
        for (int d = 0; d <= top; ++d) {
            bool blank = !started && d == 0;  // padding, not a written zero
            if (!blank && (mask >> d & 1)) continue;
            total += go(pos + 1, blank ? 0 : mask | (1 << d), tight && d == top);
        }
        if (!tight && started) memo[pos][mask] = total;
        return total;
    }
};
// [endregion]
