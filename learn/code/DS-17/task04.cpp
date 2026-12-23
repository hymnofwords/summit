#include <iostream>
#include "lichao.hpp"
// Highest price: store negated lines in the minimum tree.
int main() {
    int q;
    std::cin >> q;
    SegmentLiChao tree(-1000000000, 1000000000);
    while (q--) {
        int op;
        long long a, b, l, r;
        std::cin >> op >> a;
        if (op == 1) {
            std::cin >> b >> l >> r;
            tree.addSegment({-a, -b}, l, r);
        } else if (auto v = tree.query(a)) std::cout << -*v << '\n';
        else std::cout << "-\n";
    }
}
