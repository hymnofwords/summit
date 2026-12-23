#include <iostream>
#include <utility>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 10), q = r.get(1, 16), dense = r.get(0, 10);
    bool star = r.get(0, 3) == 0;
    std::vector<std::pair<int, int>> e;
    for (int u = 1; u <= n; ++u)
        for (int v = u + 1; v <= n; ++v)
            if ((star && u == 1) || r.get(1, 10) <= dense / (star ? 4 : 1)) e.push_back({u, v});
    std::cout << n << ' ' << e.size() << ' ' << q << '\n';
    for (auto [u, v] : e) std::cout << u << ' ' << v << '\n';
    for (int i = 0; i < q; ++i) std::cout << r.get(1, 2) << ' ' << r.get(1, n) << '\n';
}
