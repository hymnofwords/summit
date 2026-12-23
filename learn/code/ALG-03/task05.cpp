#include <iostream>
#include "mobius.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int b, m, q;
    std::cin >> b >> m >> q;
    std::vector<int> items(m);
    for (int& x : items) std::cin >> x;
    auto ways = groups_by_union(b, items);
    while (q--) {
        int u;
        std::cin >> u;
        std::cout << ways[u] << '\n';
    }
}
