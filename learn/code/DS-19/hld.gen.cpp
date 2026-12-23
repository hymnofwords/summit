#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 16), q = r.get(1, 50), top = r.get(0, 1) ? 4 : 998244352, shape = r.get(1, 3);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ' << r.get(0, top) << '\n';
    for (int i = 1; i < n; ++i) std::cout << (shape == 1 ? i - 1 : shape == 2 ? i / 2 : r.get(0, i - 1)) << ' ' << i << '\n';
    while (q--) {
        if (r.get(1, 3) == 1) std::cout << 1 << ' ' << r.get(0, n - 1) << ' ' << r.get(0, top) << ' ' << r.get(0, top) << '\n';
        else std::cout << 2 << ' ' << r.get(0, n - 1) << ' ' << r.get(0, n - 1) << ' ' << r.get(0, top) << '\n';
    }
}
