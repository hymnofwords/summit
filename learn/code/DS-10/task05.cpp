#include <iostream>
#include "nodemaps.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    MapTree tree(a);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int i, v;
            std::cin >> i >> v;
            tree.set(i, v);
            continue;
        }
        int l, r, x;
        std::cin >> l >> r >> x;
        int best = -1;   // values are at least 0
        tree.cover(l, r, [&](const std::map<int, int>& m) {
            auto it = m.upper_bound(x);
            if (it != m.begin()) best = std::max(best, std::prev(it)->first);
        });
        std::cout << best << '\n';
    }
}
