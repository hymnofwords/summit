#include <iostream>
#include "full.hpp"
// q lines: 1 pos x | 2 l r (erase) | 3 l r (reverse) | 4 l r d (add) | 5 l r (sum and min)
int main() {
    int q;
    std::cin >> q;
    FullSequence s;
    while (q--) {
        int c, a;
        std::cin >> c >> a;
        if (c == 1) {
            long long x;
            std::cin >> x;
            s.insert(a, x);
            continue;
        }
        int b;
        std::cin >> b;
        if (c == 2) s.erase(a, b);
        else if (c == 3) s.reverse(a, b);
        else if (c == 4) {
            long long d;
            std::cin >> d;
            s.add(a, b, d);
        } else {
            auto [sum, low] = s.sum_min(a, b);
            std::cout << sum << ' ' << low << '\n';
        }
    }
    std::cout << s.size() << '\n';
}
