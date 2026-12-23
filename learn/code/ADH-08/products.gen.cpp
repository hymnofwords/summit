#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 4), m = r.get(1, 3);
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n + m; ++i) std::cout << (r.get(0, 1) ? 1 : -1) << ' ';
    std::cout << '\n';
}
