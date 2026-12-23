#pragma once
#include <numeric>
#include <utility>
#include <vector>
#include "mod.hpp"

// [region forest]
// Labelled trees on n vertices that contain all the given edges, modulo m.
inline long long trees_containing(int n, const std::vector<std::pair<int, int>>& edges, long long m) {
    std::vector<int> root(n), size(n, 1);
    std::iota(root.begin(), root.end(), 0);
    auto find = [&](int v) {
        while (root[v] != v) v = root[v] = root[root[v]];
        return v;
    };
    int parts = n;
    for (auto [u, v] : edges) {
        u = find(u);
        v = find(v);
        if (u == v) return 0;              // the given edges already close a cycle
        if (size[u] < size[v]) std::swap(u, v);
        root[v] = u;
        size[u] += size[v];
        --parts;
    }
    if (parts == 1) return 1 % m;          // nothing left to add
    long long ways = power(n, parts - 2, m);
    for (int v = 0; v < n; ++v)
        if (find(v) == v) ways = ways * size[v] % m;
    return ways;
}
// [endregion]
