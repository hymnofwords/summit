#include <iostream>
#include "sparse.hpp"
int main() {
    int q;
    std::cin >> q;
    SparseSum tree(1000000000);
    while (q--) {
        int op;
        long long a, b = 0;
        std::cin >> op >> a;
        if (op != 3) std::cin >> b;
        if (op == 1) tree.add(a, b);
        else std::cout << (op == 2 ? tree.sum(a, b) : tree.first(a)) << '\n';
    }
}
