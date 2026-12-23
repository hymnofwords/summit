#include <iostream>
#include "beats.hpp"
// "1 l r v": cap. "2 l r": total. "3 l r": how many hold the range maximum.
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    Beats tree(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        --l, --r;
        if (op == 1) {
            long long v;
            std::cin >> v;
            tree.update(1, l, r, v);
        } else if (op == 2) std::cout << tree.query(4, l, r) << '\n';
        else {
            long long top = tree.query(5, l, r);
            // count places equal to top: walk down, pushing as we go
            auto count = [&](auto&& self, int k, int lo, int hi) -> int {
                if (r < lo || hi < l || tree.t[k].max1 < top) return 0;
                if (l <= lo && hi <= r) return tree.t[k].maxc;
                tree.push(k);
                int mid = (lo + hi) / 2;
                return self(self, 2 * k, lo, mid) + self(self, 2 * k + 1, mid + 1, hi);
            };
            std::cout << count(count, 1, 0, n - 1) << '\n';
        }
    }
}
