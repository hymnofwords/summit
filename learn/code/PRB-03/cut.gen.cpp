#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(2, 7), extra = r.get(0, 12);
    std::vector<std::pair<int, int>> e;
    for (int v = 1; v < n; ++v) e.push_back({r.get(0, v - 1), v});  // keeps it connected
    while (extra--) {
        int a = r.get(0, n - 1), b = r.get(0, n - 1);
        if (a != b) e.push_back({a, b});
    }
    std::cout << n << ' ' << e.size() << '\n';
    for (auto [a, b] : e) std::cout << a << ' ' << b << '\n';
}
