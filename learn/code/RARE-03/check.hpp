#pragma once
#include "gomory_hu.hpp"

// [region check]
// Removes each tree edge in turn and adds up the pipes that cross the two halves.
bool is_cut_tree(const CutTree& tree, const std::vector<Edge>& edges) {
    int n = (int)tree.parent.size();
    for (int child = 1; child < n; ++child) {
        std::vector<char> below(n, 0);
        for (int v = 0; v < n; ++v)
            for (int x = v; x != 0; x = tree.parent[x])
                if (x == child) below[v] = 1;
        long long crossing = 0;
        for (const Edge& e : edges)
            if (below[e.u] != below[e.v]) crossing += e.w;
        if (crossing != tree.value[child]) return false;
    }
    return true;
}
// [endregion]
