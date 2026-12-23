#include <iostream>
#include "multiset.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    std::uint64_t seed = std::chrono::steady_clock::now().time_since_epoch().count();
    MultisetPrints prints(a, seed);
    while (q--) {
        int l1, r1, l2, r2;
        std::cin >> l1 >> r1 >> l2 >> r2;
        std::cout << (prints.same_stock(l1, r1, l2, r2) ? "YES" : "NO") << '\n';
    }
}
