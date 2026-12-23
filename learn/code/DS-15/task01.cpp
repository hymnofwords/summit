#include <iostream>
#include "pbds.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    RankedBag bag;
    while (q--) {
        int c;
        long long x;
        std::cin >> c >> x;
        if (c == 1) bag.insert(x);
        else if (c == 2) bag.erase_one(x);
        else if (c == 3) std::cout << bag.count_less(x) << '\n';
        else std::cout << (x <= bag.size() ? bag.kth(static_cast<int>(x) - 1) : -1) << '\n';
    }
}
