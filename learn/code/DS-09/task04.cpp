#include <iostream>
#include "progression.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    ProgressionTree t(std::vector<long long>(n, 0));
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1) {
            long long x, y;
            std::cin >> x >> y;
            t.add(l, r, x, y);
        } else {
            std::cout << t.query(l, r) << '\n';
        }
    }
}
