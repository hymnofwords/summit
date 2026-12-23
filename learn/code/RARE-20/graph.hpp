#pragma once
#include <iostream>
#include <set>
#include <vector>

// An undirected simple graph. Vertices are 0..n-1.
struct Graph {
    std::vector<std::set<int>> next;
    explicit Graph(int n = 0) : next(n) {}
    int size() const { return int(next.size()); }
    void add(int u, int v) {
        next[u].insert(v);
        next[v].insert(u);
    }
    bool joined(int u, int v) const { return next[u].count(v) > 0; }
};

// Reads m lines "u v", numbered from 1.
inline Graph read_edges(int n, int m) {
    Graph g(n);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        g.add(u - 1, v - 1);
    }
    return g;
}
