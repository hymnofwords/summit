#include <iostream>
#include "dom.hpp"

// Task 02: several pumps. One extra source that feeds them all.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::vector<int>> out(n + 1);  // vertex n is the imaginary reservoir
    for (int i = 0; i < k; ++i) {
        int p;
        std::cin >> p;
        out[n].push_back(p - 1);
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        out[u - 1].push_back(v - 1);
    }
    std::vector<int> size = subtree_sizes(dominators(out, n), n);
    for (int v = 0; v < n; ++v) std::cout << size[v] << (v + 1 < n ? ' ' : '\n');
}
