#include <chrono>
#include <iostream>
#include "mincut.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    Edges e(m);
    for (auto& [u, v] : e) std::cin >> u >> v;
    std::mt19937 rng(static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::cout << min_cut(n, e, 30, rng) << '\n';
}
