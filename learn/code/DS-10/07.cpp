// "1 i v" sets a[i] = v. "2 l r x" counts copies of x. "3 l r x" prints the smallest value >= x or -.
#include <iostream>
#include "nodemaps.hpp"

// [region main]
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    MapTree tree(a);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int i, v;
            std::cin >> i >> v;
            tree.set(i, v);
            continue;
        }
        int l, r, x;
        std::cin >> l >> r >> x;
        if (type == 2) std::cout << tree.countEqual(l, r, x) << '\n';
        else if (int found = tree.smallestAtLeast(l, r, x); found == INT_MAX) std::cout << "-\n";
        else std::cout << found << '\n';
    }
}
// [endregion]
