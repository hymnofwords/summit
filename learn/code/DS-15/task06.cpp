#include <iostream>
#include "full.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    FullSequence s;
    while (q--) {
        int c, l;
        std::cin >> c >> l;
        if (c == 1) {
            long long x;
            std::cin >> x;
            s.insert(l, x);
            continue;
        }
        int r;
        std::cin >> r;
        if (c == 2) {
            std::cout << s.sum_min(l, r).first << '\n';
            s.erase(l, r);
        } else if (c == 3) {
            long long d;
            std::cin >> d;
            s.add(l, r, d);
        } else if (c == 4) s.reverse(l, r);
        else std::cout << s.sum_min(l, r).second << '\n';
    }
}
