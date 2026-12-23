#include <iostream>
#include "pbds.hpp"
// q lines "c x": 1 insert, 2 erase one copy, 3 count less, 4 count copies, 5 k-th (0-based)
int main() {
    int q;
    std::cin >> q;
    RankedBag bag;
    while (q--) {
        int c;
        long long x;
        std::cin >> c >> x;
        if (c == 1) bag.insert(x);
        else if (c == 2) std::cout << bag.erase_one(x) << '\n';
        else if (c == 3) std::cout << bag.count_less(x) << '\n';
        else if (c == 4) std::cout << bag.count(x) << '\n';
        else if (x < bag.size()) std::cout << bag.kth(static_cast<int>(x)) << '\n';
        else std::cout << "none\n";
    }
}
