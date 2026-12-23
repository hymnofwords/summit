#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 20), q = r.get(1, 50), top = r.get(0, 1) ? 4 : 998244352;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ' << r.get(0, top) << '\n';
    while (q--) {
        if (r.get(1, 3) == 1) {
            std::cout << 1 << ' ' << r.get(0, n - 1) << ' ' << r.get(0, top) << ' ' << r.get(0, top) << '\n';
        } else {
            int a = r.get(0, n - 1), b = r.get(0, n - 1);
            std::cout << 2 << ' ' << std::min(a, b) << ' ' << std::max(a, b) << ' ' << r.get(0, top) << '\n';
        }
    }
}
