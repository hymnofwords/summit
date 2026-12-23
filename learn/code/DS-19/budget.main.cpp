#include <iostream>
#include "budget.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::int64_t> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    Budget shop(v);
    while (q--) {
        int l, r;
        std::int64_t money;
        std::cin >> l >> r >> money;
        std::cout << shop.most(l, r, money) << '\n';
    }
}
