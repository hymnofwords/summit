#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 8), k = r.get(1, n);
    std::cout << n << ' ' << k << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, 2) << ' ';
    std::cout << '\n';
}
