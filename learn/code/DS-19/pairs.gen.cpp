#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 30), q = r.get(1, 60), top = r.get(1, 6);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(1, top) << (i + 1 < n ? ' ' : '\n');
    while (q--) {
        int a = r.get(0, n - 1), b = r.get(0, n - 1);
        if (r.get(1, 3) == 1) std::cout << 1 << ' ' << a << ' ' << r.get(1, top + 2) << '\n';
        else std::cout << 2 << ' ' << std::min(a, b) << ' ' << std::max(a, b) << '\n';
    }
}
