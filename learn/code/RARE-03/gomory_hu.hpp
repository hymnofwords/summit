#pragma once
#include <utility>
#include <vector>
#include "flow.hpp"

#ifndef ON_STEP
#define ON_STEP(s, t, f)
#endif

// [region tree]
struct CutTree {
    std::vector<int> parent;       // parent[0] == 0 is the root
    std::vector<long long> value;  // value[v] belongs to the edge v - parent[v]
};

CutTree gomory_hu(int n, const std::vector<Edge>& edges) {
    Flow net(n);
    for (const Edge& e : edges) net.add(e.u, e.v, e.w);
    CutTree tree{std::vector<int>(n, 0), std::vector<long long>(n, 0)};
    std::vector<int>& p = tree.parent;
    for (int s = 1; s < n; ++s) {
        int t = p[s];
        long long f = net.run(s, t);
        tree.value[s] = f;
        for (int v = 0; v < n; ++v)  // neighbours of t's group follow their own side
            if (v != s && p[v] == t && net.level[v] >= 0) p[v] = s;
        if (net.level[p[t]] >= 0) {  // t's parent is on s's side: s takes t's place
            p[s] = p[t];
            p[t] = s;
            tree.value[s] = tree.value[t];
            tree.value[t] = f;
        }
        ON_STEP(s, t, f);
    }
    return tree;
}
// [endregion]

// [region query]
// best[a][b] = smallest value on the tree path from a to b.
std::vector<std::vector<long long>> all_pairs(const CutTree& tree) {
    int n = (int)tree.parent.size();
    std::vector<std::vector<std::pair<int, long long>>> next(n);
    for (int v = 1; v < n; ++v) {
        next[v].push_back({tree.parent[v], tree.value[v]});
        next[tree.parent[v]].push_back({v, tree.value[v]});
    }
    std::vector<std::vector<long long>> best(n, std::vector<long long>(n, LLONG_MAX));
    for (int a = 0; a < n; ++a) {
        std::vector<std::pair<int, int>> stack{{a, -1}};
        while (!stack.empty()) {
            auto [u, from] = stack.back();
            stack.pop_back();
            for (auto [v, w] : next[u])
                if (v != from) {
                    best[a][v] = std::min(best[a][u], w);
                    stack.push_back({v, u});
                }
        }
    }
    return best;
}
// [endregion]
