#pragma once
#include "blossom.hpp"

// [region naive]
// The bipartite search, unchanged: inner vertices are marked, odd cycles ignored.
bool naive_augment(const Graph& g, int u, std::vector<int>& mate, std::vector<int>& used) {
    used[u] = 1;
    for (int w : g[u]) {
        if (used[w]) continue;
        used[w] = 1;
        if (mate[w] == -1 || (!used[mate[w]] && naive_augment(g, mate[w], mate, used))) {
            mate[u] = w;
            mate[w] = u;
            return true;
        }
    }
    return false;
}
// [endregion]
