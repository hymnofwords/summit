#include <algorithm>
#include <climits>
#include <iostream>
#include "interval.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    IntervalTree s;
    while (q--) {
        int c, a;
        std::cin >> c >> a;
        if (c == 3) {
            // the largest hi among all intervals with lo <= a
            int best = INT_MIN;
            for (int v = s.root; v != 0;) {
                if (s.t[v].lo <= a) {
                    best = std::max({best, s.t[v].hi, s.t[s.t[v].left].max_hi});
                    v = s.t[v].right;
                } else {
                    v = s.t[v].left;
                }
            }
            if (best >= a) std::cout << best << '\n';
            else std::cout << "NONE\n";
            continue;
        }
        int b;
        std::cin >> b;
        if (c == 1) s.insert(a, b);
        else s.erase(a, b);
    }
}
