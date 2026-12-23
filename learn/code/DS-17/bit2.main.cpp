#include <iostream>
#include "twod.hpp"
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    Bit2 grid(n, m);
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 1) {
            int r, c;
            long long v;
            std::cin >> r >> c >> v;
            grid.add(r, c, v);
        } else {
            int r1, c1, r2, c2;
            std::cin >> r1 >> c1 >> r2 >> c2;
            std::cout << grid.sum(r1, c1, r2, c2) << '\n';
        }
    }
}
