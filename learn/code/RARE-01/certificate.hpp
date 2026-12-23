#pragma once
#include "blossom.hpp"

// [region missable]
// Call after solve(). Marks every vertex that some maximum matching leaves free.
std::vector<int> missable_vertices(Blossom& solver) {
    std::vector<int> missable(solver.n, 0);
    for (int root = 0; root < solver.n; ++root) {
        if (solver.mate[root] != -1) continue;
        solver.search(root);  // fails, because the matching is maximum
        for (int v = 0; v < solver.n; ++v)
            if (solver.outer[v]) missable[v] = 1;
    }
    return missable;
}
// [endregion]

// [region bound]
// The barrier: neighbours of missable vertices that are not missable.
std::vector<int> barrier(const Graph& g, const std::vector<int>& missable) {
    std::vector<int> in(g.size(), 0);
    for (std::size_t v = 0; v < g.size(); ++v)
        if (missable[v])
            for (int w : g[v])
                if (!missable[w]) in[w] = 1;
    return in;
}

// No matching can be larger than this, whatever set was removed.
int tutte_berge_bound(const Graph& g, const std::vector<int>& removed) {
    int n = (int)g.size(), taken = 0, odd = 0;
    std::vector<int> seen(removed);
    for (int v = 0; v < n; ++v) taken += removed[v];
    for (int start = 0; start < n; ++start) {
        if (seen[start]) continue;
        std::vector<int> stack{start};
        seen[start] = 1;
        int count = 0;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            ++count;
            for (int w : g[v])
                if (!seen[w]) {
                    seen[w] = 1;
                    stack.push_back(w);
                }
        }
        odd += count % 2;
    }
    return (n + taken - odd) / 2;
}
// [endregion]
