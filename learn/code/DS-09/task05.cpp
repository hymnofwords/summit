#include <iostream>
#include <string>
#include "flip.hpp"
int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<FlipPolicy::S> leaves;
    for (char c : s) leaves.push_back(FlipPolicy::leaf(c - '0'));
    LazyTree<FlipPolicy> t(leaves);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 3) {
            int k;
            std::cin >> k;
            if (t.prod(0, n - 1).on < k) { std::cout << -1 << '\n'; continue; }
            int lo = 0, hi = n - 1;
            while (lo < hi) {  // first position whose prefix holds k lit lamps
                int mid = lo + (hi - lo) / 2;
                if (t.prod(0, mid).on >= k) hi = mid;
                else lo = mid + 1;
            }
            std::cout << lo << '\n';
        } else {
            int l, r;
            std::cin >> l >> r;
            if (type == 1) t.apply(l, r, true);
            else std::cout << t.prod(l, r).on << '\n';
        }
    }
}
