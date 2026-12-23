#pragma once
#include <vector>
#include "lct.hpp"

// [region add]
// Edges only arrive. Vertices 1..n; the k-th added edge (from 0) is node n+1+k.
struct GrowingForest {
    int n, groups, added = 0;
    long long total = 0;                  // weight of the cheapest spanning forest
    LinkCut f;
    std::vector<int> a, b;
    GrowingForest(int vertices, int max_edges) : n(vertices), groups(vertices), f(vertices + max_edges) {}

    void add(int u, int v, int w) {
        int k = added++, node = n + 1 + k;
        a.push_back(u);
        b.push_back(v);
        f.set_value(node, w);
        if (u == v) return;
        if (int top = f.path(u, v)) {
            int dearest = f.t[top].best;  // vertices carry INT_MIN, so this is an edge
            if (f.t[dearest].value <= w) return;
            total -= f.t[dearest].value;
            f.cut(dearest, a[dearest - n - 1]);
            f.cut(dearest, b[dearest - n - 1]);
        } else {
            --groups;
        }
        total += w;
        f.link(node, u);
        f.link(node, v);
    }
    // Smallest possible "largest edge" on a route from u to v (u != v). False if there is no route.
    bool bottleneck(int u, int v, int& answer) {
        int top = f.path(u, v);
        if (!top) return false;
        answer = f.t[f.t[top].best].value;
        return true;
    }
};
// [endregion]
