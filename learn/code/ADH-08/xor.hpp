#pragma once
#include <algorithm>
#include <vector>

// Unknown non-negative numbers, clues x[u] XOR x[v] = w. Find the smallest possible total.
struct Clue { int to, w; };
// [region solve]
// g[u] lists the clues at u. Returns -1 when the clues contradict each other.
long long smallest_total(const std::vector<std::vector<Clue>>& g) {
    int n = static_cast<int>(g.size());
    std::vector<int> diff(n, 0);        // x[v] XOR x[first vertex of v's group]
    std::vector<char> seen(n, 0);
    long long total = 0;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        std::vector<int> group{s};
        seen[s] = 1;
        for (std::size_t i = 0; i < group.size(); ++i) {
            int u = group[i];
            for (auto [v, w] : g[u]) {
                if (!seen[v]) { seen[v] = 1; diff[v] = diff[u] ^ w; group.push_back(v); }
                else if (diff[v] != (diff[u] ^ w)) return -1;
            }
        }
        long long size = static_cast<long long>(group.size());
        for (int bit = 0; bit < 30; ++bit) {       // every bit is its own little problem
            long long ones = 0;
            for (int v : group) ones += (diff[v] >> bit) & 1;
            total += std::min(ones, size - ones) << bit;
        }
    }
    return total;
}
// [endregion]
