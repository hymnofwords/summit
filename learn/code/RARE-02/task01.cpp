#include <iostream>
#include <utility>
#include "dom.hpp"

// Task 01: the last gate shared by two destinations of an acyclic one-way system.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> out(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        out[u - 1].push_back(v - 1);
    }
    std::vector<int> idom = dominators(out, 0);
    // Children lists, then depths from the root downwards.
    std::vector<std::vector<int>> child(n);
    for (int v = 1; v < n; ++v)
        if (idom[v] >= 0) child[idom[v]].push_back(v);
    std::vector<int> order{0}, depth(n, 0);
    for (int i = 0; i < int(order.size()); ++i)
        for (int c : child[order[i]]) depth[c] = depth[order[i]] + 1, order.push_back(c);
    std::vector<std::vector<int>> up(17, std::vector<int>(n, 0));
    for (int v : order) {
        up[0][v] = idom[v];
        for (int j = 1; j < 17; ++j) up[j][v] = up[j - 1][up[j - 1][v]];
    }
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        --a, --b;
        if (depth[a] < depth[b]) std::swap(a, b);
        for (int j = 16; j >= 0; --j)
            if (depth[a] - (1 << j) >= depth[b]) a = up[j][a];
        if (a != b) {
            for (int j = 16; j >= 0; --j)
                if (up[j][a] != up[j][b]) a = up[j][a], b = up[j][b];
            a = up[0][a];
        }
        std::cout << a + 1 << '\n';
    }
}
