#include <iostream>
#include "kruskal.brute.hpp"
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::tuple<int, int, int>> edges(m);
    for (auto& [w, u, v] : edges) std::cin >> u >> v >> w;
    while (q--) {
        int id, w;
        std::cin >> id >> w;
        std::get<0>(edges[id - 1]) = w;
        std::cout << spanning(n, edges, 1, 1).total << '\n';
    }
}
