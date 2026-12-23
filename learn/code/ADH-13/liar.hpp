#pragma once
#include <bits/stdc++.h>

// [region state]
// lies[v] = how many replies so far are false if the secret is v. Two or more: v is impossible.
struct Ledger {
    std::vector<int> lies;                                   // index 0 is unused
    explicit Ledger(int n) : lies(n + 1, 0) {}
    int alive() const {
        int count = 0;
        for (size_t v = 1; v < lies.size(); ++v) count += lies[v] < 2;
        return count;
    }
    int survivor() const {                                   // any value still possible
        for (size_t v = 1; v < lies.size(); ++v)
            if (lies[v] < 2) return static_cast<int>(v);
        return -1;
    }
    void apply(int m, bool yes) {                            // reply to "is the secret <= m?"
        for (size_t v = 1; v < lies.size(); ++v)
            if ((static_cast<int>(v) <= m) != yes) lies[v] = std::min(lies[v] + 1, 2);
    }
};
// [endregion]

// [region choose]
// A clean value can still be lied about in any of the `left` replies, or in none: left + 1 histories.
// A value with one lie already has one history: every later reply about it is true.
inline int chooseThreshold(const Ledger& g, int left) {
    const int n = static_cast<int>(g.lies.size()) - 1;
    auto weight = [&](int v) -> long long {
        if (g.lies[v] >= 2) return 0;
        return g.lies[v] == 0 ? std::max(left, 0) + 1 : 1;
    };
    long long total = 0, prefix = 0, bestGap = -1;
    for (int v = 1; v <= n; ++v) total += weight(v);
    int best = 1;
    for (int m = 1; m < n; ++m) {
        prefix += weight(m);
        const long long gap = std::llabs(total - 2 * prefix);
        if (bestGap < 0 || gap < bestGap) { bestGap = gap; best = m; }
    }
    return best;
}
// [endregion]

// Smallest q with n(q+1) <= 2^q: the counting bound for one possible lie.
inline int countingBound(int n) {
    int q = 0;
    while (static_cast<long long>(n) * (q + 1) > (1LL << q)) ++q;
    return q;
}
