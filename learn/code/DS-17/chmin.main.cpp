#include <iostream>
#include "chmin.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    ChminTree tree(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 1) {
            long long v;
            std::cin >> v;
            tree.chmin(l, r, v);
        } else std::cout << (op == 4 ? tree.sum(l, r) : tree.max(l, r)) << '\n';
    }
}
