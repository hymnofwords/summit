#include <iostream>
#include "min_count.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    MinCountTree t(std::vector<long long>(n, 0));
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        t.add(l, r, type == 1 ? 1 : -1);
        Best b = t.query(0, n - 1);
        std::cout << (b.low == 0 ? b.count : 0) << '\n';
    }
}
