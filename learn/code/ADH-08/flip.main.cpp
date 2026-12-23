#include <cstdlib>
#include <iostream>
#include "flip.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<long long>> a(n, std::vector<long long>(m));
    long long bound = 0;
    for (auto& row : a)
        for (auto& x : row) { std::cin >> x; bound += std::llabs(x); }
    auto b = a;
    auto done = make_non_negative(a);
    for (auto [kind, i] : done) {
        if (kind == 'r') for (auto& x : b[i]) x = -x;
        else for (auto& row : b) row[i] = -row[i];
    }
    bool good = a == b && static_cast<long long>(done.size()) <= bound;
    for (auto& row : b) { long long s = 0; for (auto x : row) s += x; good &= s >= 0; }
    for (int c = 0; c < m; ++c) { long long s = 0; for (auto& row : b) s += row[c]; good &= s >= 0; }
    std::cout << (good ? "OK" : "BROKEN") << '\n';
}
