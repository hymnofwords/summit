#pragma once
#include <algorithm>
#include <vector>
#include "graph.hpp"

// [region types]
struct Decomposition {
    std::vector<std::vector<int>> bag;  // bag[i]: the vertices in piece i
    std::vector<int> parent;            // parent[i] > i, or -1 for a root
    int width() const {
        int largest = 0;
        for (const auto& b : bag) largest = std::max(largest, int(b.size()));
        return largest - 1;
    }
};
// [endregion]

// [region build]
// Eliminate the vertices in this order. Each one leaves a bag: itself and the neighbours it has
// at that moment. Then its neighbours are joined to each other, and it is removed.
inline Decomposition from_order(Graph g, const std::vector<int>& order) {
    int n = g.size();
    Decomposition d;
    d.parent.assign(n, -1);
    std::vector<int> position(n);
    for (int i = 0; i < n; ++i) position[order[i]] = i;
    for (int i = 0; i < n; ++i) {
        int v = order[i];
        std::vector<int> around(g.next[v].begin(), g.next[v].end());
        int first = n;  // the neighbour that will be eliminated soonest
        for (int a : around) {
            g.next[a].erase(v);
            first = std::min(first, position[a]);
            for (int b : around)
                if (a < b) g.add(a, b);
        }
        if (first < n) d.parent[i] = first;
        around.push_back(v);
        d.bag.push_back(around);
    }
    return d;
}
// [endregion]

// [region mindegree]
// A heuristic order: always take a vertex with the fewest neighbours right now. O(n^2 + filling).
inline std::vector<int> min_degree_order(Graph g) {
    int n = g.size();
    std::vector<char> gone(n, 0);
    std::vector<int> order;
    for (int step = 0; step < n; ++step) {
        int best = -1;
        for (int v = 0; v < n; ++v)
            if (!gone[v] && (best < 0 || g.next[v].size() < g.next[best].size())) best = v;
        std::vector<int> around(g.next[best].begin(), g.next[best].end());
        for (int a : around) {
            g.next[a].erase(best);
            for (int b : around)
                if (a < b) g.add(a, b);
        }
        gone[best] = 1;
        order.push_back(best);
    }
    return order;
}
// [endregion]

// [region widthtwo]
// Returns true and fills the order exactly when the treewidth is at most 2.
inline bool width_two_order(Graph g, std::vector<int>& order) {
    int n = g.size();
    std::vector<int> ready;  // vertices with at most 2 neighbours
    std::vector<char> queued(n, 0);
    auto offer = [&](int v) {
        if (!queued[v] && g.next[v].size() <= 2) {
            queued[v] = 1;
            ready.push_back(v);
        }
    };
    for (int v = 0; v < n; ++v) offer(v);
    order.clear();
    while (!ready.empty()) {
        int v = ready.back();
        ready.pop_back();
        order.push_back(v);
        std::vector<int> around(g.next[v].begin(), g.next[v].end());
        for (int a : around) g.next[a].erase(v);
        if (around.size() == 2) g.add(around[0], around[1]);  // remember the route through v
        for (int a : around) offer(a);                        // degrees never go up
    }
    return int(order.size()) == n;
}
// [endregion]
