#pragma once
#include <utility>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;

// [region decode]
// code has n-2 labels from 0..n-1; returns the n-1 edges of its tree. n >= 2.
inline Edges decode(const std::vector<int>& code) {
    int n = static_cast<int>(code.size()) + 2;
    std::vector<int> degree(n, 1);
    for (int v : code) ++degree[v];
    int scan = 0;
    while (degree[scan] != 1) ++scan;
    int leaf = scan;                       // the smallest leaf right now
    Edges edges;
    for (int v : code) {
        edges.emplace_back(leaf, v);
        if (--degree[v] == 1 && v < scan) {
            leaf = v;                      // a new leaf behind the scan: it is the smallest
        } else {
            ++scan;
            while (degree[scan] != 1) ++scan;
            leaf = scan;
        }
    }
    edges.emplace_back(leaf, n - 1);       // label n-1 is never removed
    return edges;
}
// [endregion]

// [region encode]
inline std::vector<int> encode(int n, const Edges& edges) {
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    std::vector<int> parent(n, -1), order{n - 1}, degree(n);
    for (std::size_t head = 0; head < order.size(); ++head)    // root the tree at n-1
        for (int u : adj[order[head]])
            if (u != parent[order[head]]) {
                parent[u] = order[head];
                order.push_back(u);
            }
    for (int v = 0; v < n; ++v) degree[v] = static_cast<int>(adj[v].size());
    int scan = 0;
    while (degree[scan] != 1) ++scan;
    int leaf = scan;
    std::vector<int> code;
    for (int step = 0; step < n - 2; ++step) {
        int p = parent[leaf];
        code.push_back(p);
        if (--degree[p] == 1 && p < scan) {
            leaf = p;
        } else {
            ++scan;
            while (degree[scan] != 1) ++scan;
            leaf = scan;
        }
    }
    return code;
}
// [endregion]
