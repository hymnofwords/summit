#pragma once
#include <vector>

// p is a permutation of 0..n-1. Find q with q[q[i]] == p[i] for every i.
// [region cycles]
// The circles of p, each listed in the order p visits them.
std::vector<std::vector<int>> circles(const std::vector<int>& p) {
    std::vector<std::vector<int>> out;
    std::vector<char> seen(p.size(), 0);
    for (int i = 0; i < static_cast<int>(p.size()); ++i) {
        if (seen[i]) continue;
        std::vector<int> ring;
        for (int j = i; !seen[j]; j = p[j]) { seen[j] = 1; ring.push_back(j); }
        out.push_back(ring);
    }
    return out;
}
// [endregion]

// [region solve]
bool square_root(const std::vector<int>& p, std::vector<int>& q) {
    int n = static_cast<int>(p.size());
    q.assign(n, -1);
    std::vector<std::vector<int>> waiting(n + 1);       // one unpaired even circle per length
    for (const auto& ring : circles(p)) {
        std::size_t len = ring.size();
        if (len % 2 == 1) {
            std::size_t half = (len + 1) / 2;           // q steps half a turn and a bit
            for (std::size_t t = 0; t < len; ++t) q[ring[t]] = ring[(t + half) % len];
        } else if (waiting[len].empty()) {
            waiting[len] = ring;
        } else {
            const std::vector<int> other = waiting[len];
            waiting[len].clear();
            for (std::size_t t = 0; t < len; ++t) {     // take turns: other, ring, other, ...
                q[other[t]] = ring[t];
                q[ring[t]] = other[(t + 1) % len];
            }
        }
    }
    for (const auto& w : waiting)
        if (!w.empty()) return false;
    return true;
}
// [endregion]
