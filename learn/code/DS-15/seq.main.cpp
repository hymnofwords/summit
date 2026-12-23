#include <iostream>
#include "seq.hpp"
// n q, then n values, then q lines: 1 pos x | 2 pos | 3 l r (reverse) | 4 l r (sum) | 5 l r pos (move)
int main() {
    int n, q;
    std::cin >> n >> q;
    Sequence s;
    for (int i = 0; i < n; ++i) {
        long long x;
        std::cin >> x;
        s.insert(s.size(), x);
    }
    while (q--) {
        int c, a, b = 0;
        std::cin >> c >> a;
        if (c == 1) {
            long long x;
            std::cin >> x;
            s.insert(a, x);
        } else if (c == 2) {
            s.erase(a);
        } else {
            std::cin >> b;
            if (c == 3) s.reverse(a, b);
            else if (c == 4) std::cout << s.sum(a, b) << '\n';
            else {
                int pos;
                std::cin >> pos;
                s.move(a, b, pos);
            }
        }
    }
    std::vector<long long> out;
    s.collect(s.root, out);
    for (long long x : out) std::cout << x << ' ';
    std::cout << '\n';
}
