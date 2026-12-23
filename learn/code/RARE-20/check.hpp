#pragma once
#include <algorithm>
#include <utility>
#include <vector>
#include "graph.hpp"

// [region check]
// 0 = a tree decomposition; 1, 2, 3 = the first rule that fails. The bags form a forest.
inline int broken_rule(const Graph& g, const std::vector<std::vector<int>>& bag,
                       const std::vector<std::pair<int, int>>& links) {
    int n = g.size();
    std::vector<std::set<int>> in(n);  // in[v]: the bags that hold v
    for (int i = 0; i < int(bag.size()); ++i)
        for (int v : bag[i]) in[v].insert(i);
    for (int v = 0; v < n; ++v)
        if (in[v].empty()) return 1;  // rule 1: every vertex is somewhere
    for (int u = 0; u < n; ++u)
        for (int v : g.next[u]) {
            bool together = false;
            for (int i : in[u]) together = together || in[v].count(i) > 0;
            if (!together) return 2;  // rule 2: every edge is inside one bag
        }
    // Rule 3: the bags holding v are connected. In a forest, "connected" is bags - links = 1.
    std::vector<int> surplus(n);
    for (int v = 0; v < n; ++v) surplus[v] = int(in[v].size());
    for (auto [i, j] : links)
        for (int v : bag[i])
            if (in[v].count(j)) --surplus[v];
    for (int v = 0; v < n; ++v)
        if (surplus[v] != 1) return 3;
    return 0;
}
// [endregion]
