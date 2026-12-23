#pragma once
#include <iostream>
#include <utility>
#include "blossom.hpp"

// [region read]
Graph read_graph() {
    int n, m;
    std::cin >> n >> m;
    Graph g(n);
    while (m--) {
        int a, b;
        std::cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    return g;
}
// [endregion]
