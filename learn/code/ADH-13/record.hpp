#pragma once
#include <bits/stdc++.h>

// exceeds(i, y): is hidden value i (0-based) greater than y? Values lie in [0, limit].
// [region records]
template <class Ask>
int findMaximum(int limit, const std::vector<int>& order, Ask exceeds) {
    int best = 0;
    for (int i : order) {
        if (!exceeds(i, best)) continue;                     // one question: not a new record
        int lo = best + 1, hi = limit;                       // a record: measure it exactly
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2;
            if (exceeds(i, mid)) lo = mid + 1; else hi = mid;
        }
        best = lo;
    }
    return best;
}
// [endregion]
