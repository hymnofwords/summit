#pragma once
#include <algorithm>
#include <iostream>
#include <vector>

// [region peel]
// Removes a vertex of smallest remaining degree again and again.
struct Peel {
    std::vector<int> order;  // vertices in the order they were removed
    std::vector<int> rank;   // vertex -> place in that order
    int degeneracy = 0;      // largest degree seen at the moment of removal

    explicit Peel(const std::vector<std::vector<int>>& near) {
        int n = int(near.size());
        std::vector<int> degree(n);
        std::vector<std::vector<int>> bucket(n + 1);
        for (int v = 0; v < n; ++v) bucket[degree[v] = int(near[v].size())].push_back(v);
        rank.assign(n, -1);
        for (int low = 0; int(order.size()) < n;) {
            if (bucket[low].empty()) {
                ++low;
                continue;
            }
            int v = bucket[low].back();
            bucket[low].pop_back();
            if (rank[v] >= 0 || degree[v] != low) continue;  // an out-of-date note
            rank[v] = int(order.size());
            order.push_back(v);
            degeneracy = std::max(degeneracy, low);
            for (int to : near[v])
                if (rank[to] < 0) bucket[--degree[to]].push_back(to);
            low = std::max(0, low - 1);  // a neighbour may now be one lower
        }
    }
};
// [endregion]

inline std::vector<std::vector<int>> read_graph(bool with_positions) {
    int n = 0, m = 0;
    std::cin >> n >> m;
    long long skip = 0;
    if (with_positions)
        for (int i = 0; i < 2 * n; ++i) std::cin >> skip;
    std::vector<std::vector<int>> near(n);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        near[u - 1].push_back(v - 1);
        near[v - 1].push_back(u - 1);
    }
    return near;
}
