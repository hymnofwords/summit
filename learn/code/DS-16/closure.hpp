#pragma once
#include <bitset>
#include <vector>
#include "reach.hpp"

// [region closure]
constexpr int MAXV = 5000;

// count[v] = number of vertices reachable from v, v included. The graph is a DAG.
inline std::vector<int> reach_counts(const std::vector<std::vector<int>>& adj) {
    std::vector<int> order = topo_order(adj), count(adj.size());
    std::vector<std::bitset<MAXV>> row(adj.size());
    for (auto it = order.rbegin(); it != order.rend(); ++it) {       // children before parents
        int v = *it;
        row[v][v] = 1;
        for (int w : adj[v]) row[v] |= row[w];
        count[v] = static_cast<int>(row[v].count());
    }
    return count;
}
// [endregion]
