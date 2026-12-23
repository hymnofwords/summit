#include <iostream>
#include "msort.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    MergeSortTree tree(a);
    int last = 0;
    while (q--) {
        int l, r, x, y;
        std::cin >> l >> r >> x >> y;
        l ^= last; r ^= last; x ^= last; y ^= last;
        last = tree.countAtMost(l, r, y) - tree.countAtMost(l, r, x - 1);
        std::cout << last << '\n';
    }
}
