#include <iostream>
#include "interval.hpp"
// q lines "c lo hi": 1 insert, 2 erase one, 3 any overlap?, 4 list overlaps
int main() {
    int q;
    std::cin >> q;
    IntervalTree s;
    while (q--) {
        int c, lo, hi;
        std::cin >> c >> lo >> hi;
        if (c == 1) s.insert(lo, hi);
        else if (c == 2) std::cout << s.erase(lo, hi) << '\n';
        else if (c == 3) {
            int v = s.find_overlap(lo, hi);
            if (v != 0 && (s.t[v].hi < lo || hi < s.t[v].lo)) std::cout << "BAD\n";
            std::cout << (v != 0) << '\n';
        } else {
            std::vector<std::pair<int, int>> out;
            s.all_overlaps(s.root, lo, hi, out);
            std::cout << out.size();
            for (auto [a, b] : out) std::cout << ' ' << a << ' ' << b;
            std::cout << '\n';
        }
    }
}
