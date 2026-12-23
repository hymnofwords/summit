#pragma once
#include <iostream>
#include <utility>
#include <vector>
struct Dag {
    std::vector<std::vector<int>> adj;
    std::vector<std::pair<int, int>> asks;
};
// Input: n m q, m edges u v of a DAG, q pairs s t. Vertices 1-indexed.
inline Dag read_dag() {
    int n, m, q;
    std::cin >> n >> m >> q;
    Dag d{std::vector<std::vector<int>>(n), std::vector<std::pair<int, int>>(q)};
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        d.adj[u - 1].push_back(v - 1);
    }
    for (auto& [s, t] : d.asks) {
        std::cin >> s >> t;
        --s, --t;
    }
    return d;
}
inline std::vector<char> search_from(const Dag& d, int s) {
    std::vector<char> seen(d.adj.size(), 0);
    std::vector<int> stack{s};
    seen[s] = 1;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int w : d.adj[v])
            if (!seen[w]) {
                seen[w] = 1;
                stack.push_back(w);
            }
    }
    return seen;
}
