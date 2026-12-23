#include <iostream>
#include "beats.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    Beats tree(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op <= 3) {
            long long v;
            std::cin >> v;
            tree.update(op, l, r, v);
        } else std::cout << tree.query(op, l, r) << '\n';
    }
}
