#include <iostream>
#include "xor.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<Clue>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        std::cin >> u >> v >> w;
        g[u - 1].push_back({v - 1, w});
        g[v - 1].push_back({u - 1, w});
    }
    std::cout << smallest_total(g) << '\n';
}
