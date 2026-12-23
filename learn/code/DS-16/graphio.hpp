#pragma once
#include <iostream>
#include <utility>
#include <vector>
struct Graph {
    int n = 0, q = 0;
    std::vector<std::pair<int, int>> edges;
};
// Input: n m q, then m edges (1-indexed). Operations follow: "1 v" toggles, "2 v" asks.
inline Graph read_graph() {
    Graph g;
    int m;
    std::cin >> g.n >> m >> g.q;
    g.edges.resize(m);
    for (auto& [u, v] : g.edges) {
        std::cin >> u >> v;
        --u, --v;
    }
    return g;
}
