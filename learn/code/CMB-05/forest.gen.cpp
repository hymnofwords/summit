#include <iostream>
#include <set>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(2, 6), k = r.get(0, n - 1);
    std::set<std::pair<int, int>> e;
    for (int i = 0; i < k; ++i) {
        int u = r.get(1, n), v = r.get(1, n);
        if (u != v) e.insert({std::min(u, v), std::max(u, v)});
    }
    std::cout << n << ' ' << e.size() << ' ' << r.get(1, 1000) << '\n';
    for (auto [u, v] : e) std::cout << u << ' ' << v << '\n';
}
