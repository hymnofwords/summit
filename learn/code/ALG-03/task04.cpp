#include <iostream>
#include "sos.hpp"
#include "super.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int b, m, q;
    std::cin >> b >> m >> q;
    std::vector<long long> inside(std::size_t{1} << b, 0);
    while (m--) {
        int x;
        std::cin >> x;
        ++inside[x];
    }
    std::vector<long long> over = inside;
    subset_sums(inside);
    superset_sums(over);
    while (q--) {
        int u;
        std::cin >> u;
        std::cout << inside[u] << ' ' << over[u] << '\n';
    }
}
