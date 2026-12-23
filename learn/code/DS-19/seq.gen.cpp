#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 14), q = r.get(1, 60), top = r.get(0, 1) ? 4 : 998244352;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ' << r.get(0, top) << '\n';
    while (q--) {
        int type = r.get(1, 4), a = r.get(0, n - 1), b = r.get(0, n - 1), l = std::min(a, b), h = std::max(a, b);
        if (type == 3) std::cout << 3 << ' ' << a << ' ' << r.get(0, top) << ' ' << r.get(0, top) << '\n';
        else if (type == 2) std::cout << 2 << ' ' << l << ' ' << h << ' ' << r.get(0, n - (h - l + 1)) << '\n';
        else if (type == 1) std::cout << 1 << ' ' << l << ' ' << h << '\n';
        else std::cout << 4 << ' ' << l << ' ' << h << ' ' << r.get(0, top) << '\n';
    }
}
