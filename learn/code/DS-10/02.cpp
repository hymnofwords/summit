// "1 i v" sets a[i] = v. "2 x" prints the first index where the running total reaches x, or -1.
#include <iostream>
#include "walk.hpp"

// [region main]
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<Prefix> leaves(n);
    for (Prefix& leaf : leaves) {
        long long v;
        std::cin >> v;
        leaf = Prefix::item(v);
    }
    CardTree<Prefix> tree(leaves);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int i;
            long long v;
            std::cin >> i >> v;
            tree.set(i, Prefix::item(v));
        } else {
            long long x;
            std::cin >> x;
            std::cout << firstReaching(tree, x) << '\n';
        }
    }
}
// [endregion]
