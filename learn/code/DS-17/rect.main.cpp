#include <iostream>
#include "twod.hpp"
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    RectBit2 grid(n, m);
    while (q--) {
        int op, r1, c1, r2, c2;
        std::cin >> op >> r1 >> c1 >> r2 >> c2;
        if (op == 1) {
            long long v;
            std::cin >> v;
            grid.add(r1, c1, r2, c2, v);
        } else std::cout << grid.sum(r1, c1, r2, c2) << '\n';
    }
}
