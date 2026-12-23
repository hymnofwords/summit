#include <iostream>
#include "graph.hpp"
#include "exact.hpp"

int main() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    Graph g = read_edges(n, m);
    if (exact_treewidth(g) > 2) {
        std::cout << -1 << '\n';
        return 0;
    }
    long long sets = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
        bool fine = true;
        for (int u = 0; u < n; ++u)
            if (mask >> u & 1)
                for (int v : g.next[u]) fine = fine && !(mask >> v & 1);
        sets += fine;
    }
    std::cout << sets % 1000000007 << '\n';
}
