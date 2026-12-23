#pragma once
#include <bits/stdc++.h>
// A random tree on 1..n with every degree at most `cap`: path-like, star-like or mixed, labels shuffled.
inline std::vector<std::pair<int, int>> randomTree(int n, int cap, std::mt19937_64& rng) {
    std::vector<int> label(n + 1), degree(n + 1, 0);
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin() + 1, label.end(), rng);
    const int shape = static_cast<int>(rng() % 3);
    std::vector<std::pair<int, int>> edges;
    for (int v = 2; v <= n; ++v) {
        int p = shape == 0 ? v - 1 : shape == 1 ? 1 : 1 + static_cast<int>(rng() % (v - 1));
        while (degree[p] >= cap) p = 1 + static_cast<int>(rng() % (v - 1));
        ++degree[p]; ++degree[v];
        edges.emplace_back(label[p], label[v]);
    }
    return edges;
}
