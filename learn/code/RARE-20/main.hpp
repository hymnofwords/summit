#pragma once
#include <iostream>
#include <vector>
#include "graph.hpp"

struct Input {
    Graph g;
    std::vector<long long> weight;
};

inline Input read_input() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    std::vector<long long> weight(n);
    for (auto& w : weight) std::cin >> w;
    Graph g = read_edges(n, m);
    return {g, weight};
}
