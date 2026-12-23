#pragma once
#include <bits/stdc++.h>

// count(S) asks the judge how many edges have both ends in the set S. Vertices are 1..n.
using CountQuery = std::function<long long(const std::vector<int>&)>;

// [region finder]
class EdgeFinder {
    CountQuery ask_;
    std::map<std::pair<int, int>, long long> inside_;        // edges inside block [l, r], asked once
    long long inside(int l, int r) {
        if (l == r) return 0;                                // one vertex holds no edge: no question
        auto [it, fresh] = inside_.try_emplace({l, r}, 0);
        if (fresh) it->second = ask_(block(l, r, 0));
        return it->second;
    }
    static std::vector<int> block(int l, int r, int extra) {
        std::vector<int> set;
        for (int v = l; v <= r; ++v) set.push_back(v);
        if (extra) set.push_back(extra);
        return set;
    }
    long long links(int v, int l, int r) {                   // edges from v into [l, r], by subtraction
        const long long together = v == r + 1 ? inside(l, v) : ask_(block(l, r, v));  // same set, remember it
        return together - inside(l, r);
    }
    void split(int v, int l, int r, long long k) {           // v has exactly k neighbours in [l, r]
        if (k == 0) return;
        if (l == r) { edges.emplace_back(l, v); return; }
        const int mid = (l + r) / 2;
        const long long left = links(v, l, mid);
        split(v, l, mid, left);
        split(v, mid + 1, r, k - left);                      // the right half is free
    }
public:
    std::vector<std::pair<int, int>> edges;
    explicit EdgeFinder(CountQuery ask) : ask_(std::move(ask)) {}
    void run(int n) {
        for (int v = 2; v <= n; ++v) split(v, 1, v - 1, links(v, 1, v - 1));
    }
};
// [endregion]

// Upper bound on questions for n vertices and m edges.
inline long long questionBound(int n, long long m) {
    int levels = 0;
    while ((1 << levels) < n) ++levels;
    return 2LL * (n - 1) + 2LL * m * levels;
}
