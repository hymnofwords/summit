#pragma once
#include <iostream>
#include <utility>
#include <vector>
struct TreeInput {
    int n = 0, q = 0;
    std::vector<int> colour;
    std::vector<std::vector<int>> adj;
    std::vector<std::pair<int, int>> asks;
};
// Input: n q, n colours in [0, n), n-1 edges, q pairs. Vertices 1-indexed.
inline TreeInput read_tree() {
    TreeInput in;
    std::cin >> in.n >> in.q;
    in.colour.resize(in.n);
    for (int& c : in.colour) std::cin >> c;
    in.adj.resize(in.n);
    for (int i = 1; i < in.n; ++i) {
        int u, v;
        std::cin >> u >> v;
        in.adj[u - 1].push_back(v - 1);
        in.adj[v - 1].push_back(u - 1);
    }
    in.asks.resize(in.q);
    for (auto& [u, v] : in.asks) {
        std::cin >> u >> v;
        --u, --v;
    }
    return in;
}
// Colours on the u-v path, found by walking it (the slow, obvious way).
inline std::vector<int> walk_path(const TreeInput& in, int u, int v) {
    std::vector<int> parent(in.n, -1), queue{u};
    parent[u] = u;
    for (std::size_t i = 0; i < queue.size(); ++i)
        for (int w : in.adj[queue[i]])
            if (parent[w] < 0) {
                parent[w] = queue[i];
                queue.push_back(w);
            }
    std::vector<int> path{v};
    while (v != u) path.push_back(v = parent[v]);
    return path;
}
