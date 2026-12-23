#pragma once
#include <algorithm>
#include <vector>
#include "graph.hpp"

// Exact treewidth by dynamic programming over sets of eliminated vertices. For n <= 16.
// When v is eliminated after the set S, its neighbours are the vertices it can reach through S.
inline int exact_treewidth(const Graph& g) {
    int n = g.size();
    std::vector<int> best(1u << n, n);
    best[0] = -1;
    for (int s = 0; s < 1 << n; ++s)
        for (int v = 0; v < n; ++v) {
            if (s >> v & 1) continue;
            int seen = 1 << v, degree = 0;
            std::vector<int> todo{v};
            while (!todo.empty()) {
                int x = todo.back();
                todo.pop_back();
                for (int y : g.next[x]) {
                    if (seen >> y & 1) continue;
                    seen |= 1 << y;
                    if (s >> y & 1) todo.push_back(y);
                    else ++degree;
                }
            }
            int& target = best[s | 1 << v];
            target = std::min(target, std::max(best[s], degree));
        }
    return best.back();
}
