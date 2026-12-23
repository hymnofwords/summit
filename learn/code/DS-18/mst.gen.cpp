#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 8), m = r.get(1, 40), top = r.get(1, 30);
    std::cout << n << ' ' << m << '\n';
    while (m--) std::cout << r.get(1, n) << ' ' << r.get(1, n) << ' ' << r.get(-top, top) << '\n';
}
