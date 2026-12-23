#include <iostream>
#include "sparse.hpp"
int main() {
    int q;
    std::cin >> q;
    SparseCover tree(1000000000);
    while (q--) {
        int op;
        long long l, r;
        std::cin >> op >> l >> r;
        if (op == 6) std::cout << tree.count(l, r) << '\n';
        else tree.paint(l, r, op == 4);
    }
}
