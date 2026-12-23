#include <chrono>
#include <iostream>
#include "lasvegas.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> e(m);
    for (auto& [u, v] : e) std::cin >> u >> v;
    std::mt19937 rng(static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::vector<int> colour = half_cut(n, e, rng);
    int across = 0;
    for (auto [u, v] : e) across += colour[u] != colour[v];
    std::cout << (2 * across >= m ? "OK" : "BAD") << '\n';
}
