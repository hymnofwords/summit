#include <algorithm>
#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 8), q = r.get(1, 8), top = r.get(1, 4);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(1, top) << ' ';
    std::cout << '\n';
    while (q--) {
        int len = r.get(1, n);
        int l1 = r.get(0, n - len), l2 = r.get(0, n - len);
        int r2 = l2 + len - 1;
        if (r.get(0, 4) == 0) r2 = r.get(l2, n - 1);
        std::cout << l1 << ' ' << l1 + len - 1 << ' ' << l2 << ' ' << r2 << '\n';
    }
}
