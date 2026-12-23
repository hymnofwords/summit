#pragma once
#include <vector>
#include "digits.hpp"

// How many x in [1, n] write more zeros than ones.
// [region lopsided]
struct Lopsided {
    std::vector<int> limit;
    std::vector<std::vector<long long>> memo;  // [pos][diff + 20], free and started

    explicit Lopsided(long long n)
        : limit(digits_of(n)), memo(limit.size(), std::vector<long long>(41, -1)) {}

    // diff: written zeros minus written ones.
    long long go(int pos, int diff, bool tight, bool started) {
        if (pos == (int)limit.size()) return started && diff > 0;  // the number 0 is not a badge
        bool reuse = !tight && started;
        if (reuse && memo[pos][diff + 20] != -1) return memo[pos][diff + 20];
        int top = tight ? limit[pos] : 9;
        long long total = 0;
        for (int d = 0; d <= top; ++d) {
            bool now = started || d != 0;
            int next = diff;
            if (now && d == 0) ++next;
            if (d == 1) --next;
            total += go(pos + 1, next, tight && d == top, now);
        }
        if (reuse) memo[pos][diff + 20] = total;
        return total;
    }
    long long count() { return go(0, 0, true, false); }
};
// [endregion]
