#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 8), m = r.get(1, 16), q = r.get(1, 24), top = r.get(1, 30);
    std::cout << n << ' ' << m << ' ' << q << '\n';
    for (int i = 0; i < m; ++i) std::cout << r.get(1, n) << ' ' << r.get(1, n) << ' ' << r.get(-top, top) << '\n';
    while (q--) std::cout << r.get(1, m) << ' ' << r.get(-top, top) << '\n';
}
