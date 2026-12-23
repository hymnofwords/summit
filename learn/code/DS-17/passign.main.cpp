#include <iostream>
#include "plazy.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    PersistAssign tree(a);
    std::vector<int> root{tree.build(0, n - 1, a)};
    while (q--) {
        int op, v, l, r;
        std::cin >> op >> v >> l >> r;
        if (op == 1) {
            long long x;
            std::cin >> x;
            root.push_back(tree.assign(root[v], l, r, x));
        } else std::cout << tree.sum(root[v], l, r) << '\n';
    }
}
