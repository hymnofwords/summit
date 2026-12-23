#pragma once
#include <utility>
#include <vector>

// [region triangles]
// Number of triangles in a simple graph (no loops, no repeated edges).
inline long long count_triangles(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<int> degree(n, 0), mark(n, -1);
    for (auto [u, v] : edges) ++degree[u], ++degree[v];
    auto before = [&](int u, int v) {              // smaller degree first, ties by number
        return degree[u] != degree[v] ? degree[u] < degree[v] : u < v;
    };
    std::vector<std::vector<int>> out(n);
    for (auto [u, v] : edges)
        before(u, v) ? out[u].push_back(v) : out[v].push_back(u);
    long long found = 0;
    for (int u = 0; u < n; ++u) {
        for (int v : out[u]) mark[v] = u;          // stamp the friends of u
        for (int v : out[u])
            for (int w : out[v]) found += mark[w] == u;
    }
    return found;
}
// [endregion]
