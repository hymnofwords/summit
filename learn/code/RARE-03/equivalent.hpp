#pragma once
#include "gomory_hu.hpp"

// [region equivalent]
// Right values, but removing a tree edge need not give a minimum cut.
CutTree flow_equivalent(int n, const std::vector<Edge>& edges) {
    Flow net(n);
    for (const Edge& e : edges) net.add(e.u, e.v, e.w);
    CutTree tree{std::vector<int>(n, 0), std::vector<long long>(n, 0)};
    for (int s = 1; s < n; ++s) {
        int t = tree.parent[s];
        tree.value[s] = net.run(s, t);
        for (int v = s + 1; v < n; ++v)
            if (tree.parent[v] == t && net.level[v] >= 0) tree.parent[v] = s;
    }
    return tree;
}
// [endregion]
