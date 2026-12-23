#include <iostream>
#include "lazy_min.hpp"
#include "lazy_sum.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    RangeAddSum s(a);
    RangeAddMin m(a);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1) {
            long long x;
            std::cin >> x;
            s.add(l, r, x);
            m.add(l, r, x);
        } else {
            std::cout << s.query(l, r) << ' ' << m.query(l, r) << '\n';
        }
    }
}
