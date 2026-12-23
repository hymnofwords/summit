#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(0, 6), m = r.get(1, 12);
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < m; ++i) std::cout << r.get(0, (1 << n) - 1) << ' ';
    std::cout << '\n';
}
