#include <iostream>
#include "dom.hpp"

// Task 03: put a new vertex in the middle of every street.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, s, t;
    std::cin >> n >> m >> s >> t;
    --s, --t;
    std::vector<std::vector<int>> out(n + m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        out[u - 1].push_back(n + i);
        out[n + i].push_back(v - 1);
    }
    std::vector<int> idom = dominators(out, s);
    if (idom[t] < 0) {
        std::cout << -1 << '\n';
        return 0;
    }
    std::vector<int> streets;
    for (int v = t; v != s; v = idom[v])
        if (v >= n) streets.push_back(v - n + 1);
    std::cout << streets.size() << '\n';
    for (int i = int(streets.size()) - 1; i >= 0; --i) std::cout << streets[i] << (i ? ' ' : '\n');
}
