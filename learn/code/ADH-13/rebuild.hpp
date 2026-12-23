#pragma once
#include <bits/stdc++.h>

// Rebuild a tree rooted at 1 from distance questions. dist(a, b) is the number of edges between a and b.
// Returns parent[2..n]. Fast when every vertex has few children.
// [region rebuild]
template <class Dist>
std::vector<int> rebuildTree(int n, Dist dist) {
    std::vector<int> depth(n + 1, 0), parent(n + 1, 0), order;
    for (int v = 2; v <= n; ++v) { depth[v] = dist(1, v); order.push_back(v); }
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return depth[a] < depth[b]; });
    std::vector<std::vector<int>> child(n + 1);
    std::vector<int> size(n + 1, 0);
    std::function<int(int)> measure = [&](int v) {
        size[v] = 1;
        for (int c : child[v]) size[v] += measure(c);
        return size[v];
    };
    for (int u : order) {                                    // every ancestor of u is already placed
        measure(1);
        int top = 1, known = -1;                             // u is below top; `known` may skip one question
        while (true) {
            std::vector<int> path{top};                      // follow the biggest child to a leaf
            while (!child[path.back()].empty()) {
                const auto& kids = child[path.back()];
                path.push_back(*std::max_element(kids.begin(), kids.end(), [&](int a, int b) { return size[a] < size[b]; }));
            }
            const int leaf = path.back();
            const int d = known >= 0 ? known : dist(u, leaf);
            const int branch = (depth[u] + depth[leaf] - d) / 2;        // depth where the two routes part
            const int fork = path[branch - depth[top]];
            if (branch == depth[u] - 1) { parent[u] = fork; break; }    // the fork is the parent
            // u hangs deeper, under some other child of the fork. Try them one at a time.
            const int heavy = branch - depth[top] + 1 < static_cast<int>(path.size()) ? path[branch - depth[top] + 1] : 0;
            int chosen = 0;
            known = -1;
            std::vector<int> others;
            for (int c : child[fork])
                if (c != heavy) others.push_back(c);
            for (size_t i = 0; i < others.size() && !chosen; ++i) {
                int end = others[i];
                while (!child[end].empty())
                    end = *std::max_element(child[end].begin(), child[end].end(), [&](int a, int b) { return size[a] < size[b]; });
                const int answer = dist(u, end);
                if ((depth[u] + depth[end] - answer) / 2 > branch) { chosen = others[i]; known = answer; }
            }
            top = chosen;                                    // exactly one of them contains u
        }
        child[parent[u]].push_back(u);
    }
    return parent;
}
// [endregion]
