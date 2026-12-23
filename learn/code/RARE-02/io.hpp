#pragma once
#include <iostream>
#include <vector>
// Input: n m s, then m directed edges u v (vertices 1..n).
struct Input {
    int n = 0, s = 0;
    std::vector<std::vector<int>> out;
};
inline Input read_graph() {
    Input g;
    int m = 0;
    std::cin >> g.n >> m >> g.s;
    --g.s;
    g.out.resize(g.n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.out[u - 1].push_back(v - 1);
    }
    return g;
}
// idom of each vertex, 1-based; the root prints itself, unreachable vertices print 0.
inline void print_idom(const std::vector<int>& idom) {
    for (std::size_t v = 0; v < idom.size(); ++v) std::cout << (v ? " " : "") << idom[v] + 1;
    std::cout << '\n';
}
