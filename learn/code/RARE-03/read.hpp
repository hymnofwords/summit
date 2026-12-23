#pragma once
#include <iostream>
#include <vector>
#include "flow.hpp"

struct Input { int n; std::vector<Edge> edges; };

Input read_network() {
    Input in;
    int m;
    std::cin >> in.n >> m;
    in.edges.resize(m);
    for (Edge& e : in.edges) std::cin >> e.u >> e.v >> e.w;
    return in;
}
