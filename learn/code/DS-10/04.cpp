// "1 l r x": count of values <= x. "2 l r x": smallest value >= x or -. "3 l r k": k-th smallest.
// "4 l r x": sum of values <= x.
#include <iostream>
#include "msort.hpp"

// [region main]
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    MergeSortTree tree(a);
    while (q--) {
        int type, l, r, x;
        std::cin >> type >> l >> r >> x;
        if (type == 1) std::cout << tree.countAtMost(l, r, x) << '\n';
        if (type == 2) {
            int found = tree.smallestAtLeast(l, r, x);
            if (found == INT_MAX) std::cout << "-\n";
            else std::cout << found << '\n';
        }
        if (type == 3) std::cout << tree.kth(l, r, x) << '\n';
        if (type == 4) std::cout << tree.sumAtMost(l, r, x) << '\n';
    }
}
// [endregion]
