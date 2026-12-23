#include <iostream>
#include <vector>
#include "multiset.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    MultisetPrints prints(a, std::random_device{}());
    while (q--) {
        int l1, r1, l2, r2;
        std::cin >> l1 >> r1 >> l2 >> r2;
        std::cout << (prints.same_stock(l1 - 1, r1 - 1, l2 - 1, r2 - 1) ? "YES\n" : "NO\n");
    }
}
