#include <iostream>
#include <utility>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = static_cast<int>(r.get(1, 9)), p = static_cast<int>(r.get(0, 100));
    std::vector<std::pair<int, int>> e;
    for (int u = 1; u <= n; ++u)
        for (int v = u + 1; v <= n; ++v)
            if (r.get(1, 100) <= p) e.push_back({u, v});
    std::cout << n << ' ' << e.size() << '\n';
    for (auto [u, v] : e) std::cout << u << ' ' << v << '\n';
}
